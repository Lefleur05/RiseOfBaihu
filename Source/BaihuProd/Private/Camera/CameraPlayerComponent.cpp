#include "Camera/CameraPlayerComponent.h"
#include "Camera/CustomPlayerCameraManager.h"
#include "Component/PlayerMovementComponent.h"
#include <utility.h>
#include <Subsystem/World/FocusPointSubsystem.h>
#include "Components/ArrowComponent.h"

UCameraPlayerComponent::UCameraPlayerComponent()
{	
	PrimaryComponentTick.bCanEverTick = true;

	speedOfSpringArmAnimation = 0.01f;
	speedOfFOVAnimation = 0.03f;
	alphaCameraPosition = 0.01f;

	distanceSpringArm = 300.0f;
	targetFOV = 90.0f;
	delayIdleAnimation = 5.0f;

	relativeLocationCamera = FVector::ZeroVector;
	relativeRotationCamera = FRotator::ZeroRotator;

	playerCameraManager = nullptr;
	springArm = nullptr;
	playerOwner = nullptr;
}

void UCameraPlayerComponent::BeginPlay()
{
	Super::BeginPlay();
	ONE_FRAME_DELAY(this, Init());
}

void UCameraPlayerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateFOV();
	UpdateSpringArmLenght();
	UpdateCameraPosition();
	UpdateCameraRotation();
	UpdateSpringArmProbeSize();
	/*if(playerOwner)
		LOG(FString::SanitizeFloat(playerOwner->GetViewRotation().Pitch));*/
}

void UCameraPlayerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CLEAR_TIMER(animations.idle);
	CLEAR_TIMER(animations.stomp);
	Super::EndPlay(EndPlayReason);
}

void UCameraPlayerComponent::Init()
{
	playerOwner = Cast<APlayerCharacter>(OWNER);
	if (!playerOwner) return;

	springArm = playerOwner->GetSpringArm();

	CAST(APlayerController, _controller, playerOwner->Controller);
	if (!_controller)
		return LOG_ERROR("The Controller is null");

	playerCameraManager = Cast<ACustomPlayerCameraManager>(_controller->PlayerCameraManager);
	if (playerCameraManager == nullptr)
		return LOG_ERROR("Cast has failed , check if the camera manager is '' ROB_BP_CustomPlayerCameraManager '' in the BP_ThirdPersonController");
	if (playerCameraManager)
	{
		playerCameraManager->SetCamera(this);
		SetRequireClamp();
	}

	//Activate The Motion Blur Amount and Motion Blur Max .
	PostProcessSettings.bOverride_MotionBlurAmount = 1;
	PostProcessSettings.bOverride_MotionBlurMax = 1;

	UpdateMotionBlur(true);

	//Bind a methods on the events OnNewState
	if (playerOwner)
		playerOwner->OnNewState().AddDynamic(this, &UCameraPlayerComponent::ExecuteCurrentStateAnimation);

	InitCallbacks();
}

void UCameraPlayerComponent::InitCallbacks()
{
	animStateCallback.Add(EStateBaihu::IDLE, [&]() {IdleState(); });
	//animStateCallback.Add(EStateBaihu::STOMP, [&]() {StompState(); });
}

void UCameraPlayerComponent::UpdateFOV()
{
	if (!FMath::IsNearlyEqual(targetFOV, FieldOfView, 0.3f))
		FieldOfView = UKML::Lerp(FieldOfView, targetFOV, DELTATIME);
}

void UCameraPlayerComponent::UpdateCameraPosition()
{
	if (!springArm || !this) return;
	if (!GetRelativeLocation().Equals(relativeLocationCamera, 0.1f))
	{
		SetRelativeLocation(UKML::VLerp(GetRelativeLocation(), relativeLocationCamera, DELTATIME));
	}
}

void UCameraPlayerComponent::UpdateCameraRotation()
{
	if (!springArm || !this) return;
	if (!GetRelativeRotation().Equals(relativeRotationCamera, 0.1f))
	{
		SetRelativeRotation(UKML::RLerp(GetRelativeRotation(), relativeRotationCamera, DELTATIME , true));
	}
}

void UCameraPlayerComponent::UpdateSpringArmLenght()
{
	if (!springArm) return;
	if (!FMath::IsNearlyEqual(springArm->TargetArmLength, distanceSpringArm, 0.1f))
	{
		springArm->TargetArmLength = UKML::Lerp(springArm->TargetArmLength, distanceSpringArm, DELTATIME);
	}
}

void UCameraPlayerComponent::UpdateSpringArmProbeSize()
{
	if (!springArm) return;
	if (!FMath::IsNearlyEqual(springArm->ProbeSize, probeSizeSpringArm, 0.1f))
	{
		//springArm->ProbeSize = UKML::FInterpTo_Constant(springArm->ProbeSize, probeSizeSpringArm, DELTATIME, 0.10f);
	}
}

void UCameraPlayerComponent::IdleState()
{
	CLEAR_TIMER(animations.idle);
	if (useIdleAnimation)
	{
		TIMER_LOOP(OWNER, animations.idle, IdleAnim() , delayIdleAnimation, 0.001f);
	}
}

void UCameraPlayerComponent::IdleAnim()
{
	if (playerOwner->GetCurrentState() != IDLE || playerOwner->GetLastState() == IDLE)
	{
		CLEAR_TIMER(animations.idle);
		//playerOwner->GetPlayerMovement()->SetCanRotate(true);
		constantForIdle = 0.0f;
		return;
	}
	else
	{
		if (distanceSpringArm < 1500)
			distanceSpringArm += 0.015f * 5;
		else if(constantForIdle < 3000)
			constantForIdle += 0.015f * 10;

		FRotator _playerRot = playerOwner->GetControlRotation();
		double _playerYaw = _playerRot.Yaw;
		if (_playerYaw >= 359.0f)
			_playerYaw = 0.0f;
		double _target = _playerYaw + (2 * 0.015f * (currentStateData->distanceSpringArm / (distanceSpringArm + constantForIdle)));
		float _Yaw = UKML::FInterpTo_Constant(_playerYaw, _target, 0.015f, 1.0f);
		playerOwner->Controller->SetControlRotation(FRotator(_playerRot.Pitch, _Yaw, _playerRot.Roll));
	}
}

void UCameraPlayerComponent::StompState()
{
	if(animations.stomp.IsValid())return;
	CLEAR_TIMER(animations.stomp);
	TIMER_LOOP(OWNER, animations.stomp, StompAnim(), 0.01, 0.01);
}

void UCameraPlayerComponent::StompAnim()
{
	if (playerOwner->GetCurrentState() != STOMP)
	{
		clampForStomp = 280.0f;
		playerOwner->GetPlayerMovement()->SetCanRotate(true);
		CLEAR_TIMER(animations.stomp);
		playerOwner->SetStateOfBaihu(EStateBaihu::IDLE);
		return;
	}

	float _currentPitch = playerOwner->GetViewRotation().Pitch;
	if (!FMath::IsNearlyEqual(_currentPitch, clampForStomp, 1.0E-0F))
	{
		float _lerp = DELTATIME * stompPitchForce;
		playerOwner->AddControllerPitchInput(_lerp);
		return;
	}

	if (playerOwner->GetMovementComponent()->IsMovingOnGround())
	{
		playerOwner->SetStateOfBaihu(EStateBaihu::IDLE);
		playerOwner->GetPlayerMovement()->SetCanRotate(true);
		CLEAR_TIMER(animations.stomp);
	}
}

void UCameraPlayerComponent::SetData(const TEnumAsByte<EStateBaihu>& _state)
{
	// Set current state data to the new data state 
	currentStateOfBaihu = _state;
	currentStateData = stateData.FindRef(_state);

	if (!currentStateData)
	{
		//LOG("NO DATA STATE FOUND , CHECK IN THE BP_PLAYER IF THE ''TMAP'' OF DATA ASSET IS CORRECTLY DONE !!! ");
		return;
	}

	if (!enableDataSettings) return;

	targetFOV = currentStateData->FOV;
	distanceSpringArm = currentStateData->distanceSpringArm;
	relativeLocationCamera = currentStateData->locationCamera;
	relativeRotationCamera = currentStateData->rotationCamera;
	alphaCameraPosition = currentStateData->animationSpeed;
	PostProcessSettings.MotionBlurAmount = currentStateData->motionBlurAmount;
	//probeSizeSpringArm = currentStateData->probeSize;
	springArm->ProbeSize = currentStateData->probeSize;

	if (!useClamp)
	{
		SetClampForState(currentStateData->ClampMinXAxis, currentStateData->ClampMaxXAxis);
	}
}

void UCameraPlayerComponent::ExecuteCurrentStateAnimation(TEnumAsByte<EStateBaihu> _currentStateOfBaihu)
{
	if (currentStateOfBaihu == _currentStateOfBaihu) return;

	SetData(_currentStateOfBaihu);
	if (animStateCallback.Contains(_currentStateOfBaihu))
	{
		animStateCallback[_currentStateOfBaihu]();
	}
}

void UCameraPlayerComponent::UpdateMotionBlur(bool _value)
{
	float _state = _value ? 0.5f : 0;
	/*PostProcessSettings.bOverride_MotionBlurAmount = _state;
	PostProcessSettings.bOverride_MotionBlurMax = _state;*/

	PostProcessSettings.MotionBlurAmount = _state;
	PostProcessSettings.MotionBlurMax = _state * 10.0f;
}

void UCameraPlayerComponent::ActivateClamp()
{
	useClamp = true;
	if (!playerCameraManager) return;
	playerCameraManager->ClampPitchTarget(300, 10);
}

void UCameraPlayerComponent::DeactivateClamp()
{
	useClamp = false;
	if (!playerCameraManager) return;
	playerCameraManager->ResetViewPitch();
	playerCameraManager->ResetViewYaw();
	SetRequireClamp();
}

void UCameraPlayerComponent::UseIdleAnimation(bool _useIdleAnim)
{
	useIdleAnimation = _useIdleAnim;
}

void UCameraPlayerComponent::ResetCameraLoc()
{
	if (!playerOwner || !springArm) return;
	TIMER_LOOP(GetWorld(), resetCameraLocHandle, LerpResetCameraLoc(), 0.001f, 0.001f);
}

void UCameraPlayerComponent::StartFocus()
{
	if (!toggleFocus)
	{
		TIMER_LOOP(GetWorld(), focusHandleTarget, SetFocusTarget(), 0.2f, 0.2f);
		TIMER_LOOP(GetWorld(), focusHandleFocus, FocusOnInterest(), 0.01f, 0.01f);
		toggleFocus = true;
		return;
	}
	EndFocus();
}

void UCameraPlayerComponent::SetFocusTarget()
{
	UFocusPointSubsystem* _sub = GetWorld()->GetSubsystem<UFocusPointSubsystem>();
	if (_sub)
	{
		currentFocusTarget = _sub->GetClosestFocusPoint(playerOwner->GetActorLocation(), playerOwner->GetActorForwardVector());
	}
}

void UCameraPlayerComponent::FocusOnInterest()
{
	if (!currentFocusTarget) return;
	FHitResult _result;
	bool _hit = UKSL::LineTraceSingleForObjects(GetWorld(),
		playerOwner->GetActorLocation(),
		currentFocusTarget->GetActorLocation(),
		focusLayers,
		false,
		{currentFocusTarget},
		EDrawDebugTrace::None,
		_result,
		true);

	if (_hit) return;
	if (APlayerController* _controller = Cast<APlayerController>(playerOwner->GetController()))
	{
		FRotator _lookAt = UKML::FindLookAtRotation(playerOwner->GetActorLocation(), currentFocusTarget->GetActorLocation() + FVector(0.0f, focusOffsetRight, focusOffsetUp));
		FRotator _rot = FMath::Lerp(_controller->GetControlRotation(), _lookAt, 0.075f);
		_controller->SetControlRotation(_rot);
	}
}

void UCameraPlayerComponent::EndFocus()
{
	CLEAR_TIMER(focusHandleTarget);
	CLEAR_TIMER(focusHandleFocus);
	toggleFocus = false;
}

void UCameraPlayerComponent::LaunchFocusOnSpecificActor(AActor* _toFocus, float _time)
{
	if (IsValid(_toFocus))
	{
		useIdleAnimation = false;
		enableDataSettings = false;
		specificFocusTarget = _toFocus;
		TIMER_LOOP(GetWorld(), focusSpecificHandle, FocusOnSpecificActor(), 0.001f, 0.001f);
		TIMER(GetWorld(), stopFocusSpecificHandle, StopFocusOnSpecificActor(), _time);
		targetFOV = 45.0f;
		playerOwner->DisablePlayerInput();
	}
}

void UCameraPlayerComponent::FocusOnSpecificActor()
{
	if (APlayerController* _controller = Cast<APlayerController>(playerOwner->GetController()))
	{
		if (!specificFocusTarget) return;
		FRotator _lookAt = UKML::FindLookAtRotation(playerOwner->GetActorLocation(), specificFocusTarget->GetActorLocation());
		FRotator _rot = FMath::Lerp(_controller->GetControlRotation(), _lookAt, 0.075f);
		_controller->SetControlRotation(_rot);
	}
}

void UCameraPlayerComponent::StopFocusOnSpecificActor()
{
	useIdleAnimation = true;
	enableDataSettings = true;
	specificFocusTarget = nullptr;
	CLEAR_TIMER(focusSpecificHandle);
	targetFOV = currentStateData->FOV;
	playerOwner->EnablePlayerInput();
}

void UCameraPlayerComponent::ResetIdleState(const FInputActionValue& _value)
{
	constantForIdle = 0.0f;
	if(currentStateData)
		distanceSpringArm = currentStateData->distanceSpringArm;
	IdleState();
}

void UCameraPlayerComponent::SetRequireClamp()
{
	if (!playerCameraManager) return;
	playerCameraManager->ClampPitchTarget(280.0f, 85.0f);
}

void UCameraPlayerComponent::SetClampForState(float _clampMin, float _clampMax)
{
	if (!playerCameraManager) return;
	playerCameraManager->ClampPitchTarget(_clampMax, _clampMin);
}

void UCameraPlayerComponent::LerpResetCameraLoc()
{
	if (APlayerController* _controller = Cast<APlayerController>(playerOwner->GetController()))
	{
		FRotator _rot = FMath::RInterpTo(_controller->GetControlRotation(), playerOwner->GetActorRotation(), DELTATIME, 0.50f);
		_controller->SetControlRotation(_rot);
		FVector _isEnded = playerOwner->GetCamera()->GetForwardVector() - playerOwner->GetActorForwardVector();
		if (_isEnded.Length() <= 0.09f)
		{
			CLEAR_TIMER(resetCameraLocHandle);
		}
	}
}