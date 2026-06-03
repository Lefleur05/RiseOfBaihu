#include "Component/PlayerMovementComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Curves/CurveFloat.h"
#include "Player/PlayerCharacter.h"
#include <Kismet/KismetMathLibrary.h>
#include "Camera/CameraPlayerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CustomPlayerCameraManager.h"
#include "Player/DataAsset/PlayerMovementDataAsset.h"
#include "Utility.h"
#include <Kismet/GameplayStatics.h>
#include "Components/BoxComponent.h"
#include "Player/Component/HookComponent.h"
#include "GPE/Bounce.h"
#include "GPE/Water.h"
#include <GPE/GravityTree.h>
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"


UPlayerMovementComponent::UPlayerMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void UPlayerMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
	UpdateMaxSpeed(DeltaTime);
	UpdateAccelerationAndDecceleration();
	UpdateSprint();
	UpdateLastVelocity();
	UpdateTreeGravity();
	UpdateSlideInSlope();
	UpdateJump();
	RebondCollision();
	UpdateRotationToTheGround();
	UpdateDriftAfterSprint();
	//Debug
	DebugVariable(DeltaTime);
	//FRAME_LOG_CUSTOM(FString::SanitizeFloat(character->GetControlRotation().Pitch), White);
}

void UPlayerMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	//Clear All Timer's when the player travel another level 
	CLEAR_TIMER(timerSlideCoolDown);
	CLEAR_TIMER(timerSlideDuration);
	CLEAR_TIMER(timerTransitionStandingCrouch);
	CLEAR_TIMER(timerCanNotGetUp);
	//CLEAR_TIMER(timerPropulsion);
	//CLEAR_TIMER(timerAgility);
	//CLEAR_TIMER(timerAgilityCoolDown);
}

void UPlayerMovementComponent::Init()
{
	character = Cast<APlayerCharacter>(GetOwner());
	if (!character)return;
	if (!dataAsset)return;

	lastValidPos = character->GetActorLocation();
	lastValidRot = character->GetActorRotation();
	MaxWalkSpeed = dataAsset->maxWalkSpeed;
	/*Jump on Speed
	if(dataAsset->useCurveForJumpZVelocity && dataAsset->jumpZVelocity)
		JumpZVelocity = dataAsset->jumpZVelocityCurve->GetFloatValue(0.0f);
	else
		JumpZVelocity = dataAsset->jumpZVelocity;*/
	JumpZVelocity = dataAsset->jumpZVelocity;
	character->JumpMaxHoldTime = dataAsset->jumpMaxHoldTime;
	//BrakingDecelerationWalking = dataAsset->walkDecceleration;
	BrakingFrictionFactor = dataAsset->groundFriction;
	if (dataAsset->useCustomAirControl)
		AirControl = 0.0f;
	else
		AirControl = dataAsset->airControl;
	bOrientRotationToMovement = dataAsset->orientToMovement;
	character->bUseControllerRotationYaw = !dataAsset->orientToMovement;
	startDashVelocity = FVector::Zero();
	initialCapsulHalfHeight = character->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	//SetWalkableFloorAngle(75.0f);
	//LOG("UPlayerMovmentComponent::Init");

}

#pragma region Update

void UPlayerMovementComponent::DebugVariable(float _deltatime)
{
	if (!dataAsset) return;
	if (!dataAsset->showDebugCurrentMovement)return;
	if (dataAsset->showDebugCurrentDeceleration)
		FRAME_LOG_CUSTOM("currentDeceleration : " + FString::SanitizeFloat(BrakingDecelerationWalking), Green);
	if (dataAsset->showDebugCurrentAcceleration)
		FRAME_LOG_CUSTOM("currentAcceleration : " + FString::SanitizeFloat(MaxAcceleration), Magenta);
	if (dataAsset->showDebugCurrentMaxWalkSpeed)
		FRAME_LOG_CUSTOM("currentMaxWalkSpeed : " + FString::SanitizeFloat(MaxWalkSpeed), Red);
	if (dataAsset->showDebugCurrentSpeed)
		FRAME_LOG_CUSTOM("CurrentSpeed : " + FString::SanitizeFloat(Velocity.Length()), Blue);
}

void UPlayerMovementComponent::UpdateMaxSpeed(float _deltatime)
{
	if (!character)return;
	if (!dataAsset)return;
	TObjectPtr<UHookComponent> _hook = character->GetHookComponent();
	TObjectPtr<UDashComponent> _dash = character->GetDashComponent();
	if (!_dash || _dash->GetInDash()) return;
	if (!_hook || _hook->UsingHook() && !dataAsset->canSwitchInAir && !IsMovingOnGround())
	{
		MaxWalkSpeed = dataAsset->maxRunSpeed;
		return;
	}

	float _currentSpeed = Velocity.Length();

	//V1
	/*if (isSprinting && _currentSpeed >= dataAsset->maxRunSpeed)
	{
		MaxWalkSpeed = dataAsset->maxSprintSpeed;
		//FRAME_LOG_CUSTOM("SPRINT SPEED", Red);
		if (stateSprint)return;
		character->SetStateOfBaihu(SPRINT);
		stateSprint = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateRun = false;
		return;
	}
	//NO NEED FOR THIS VERIFICATION => WITH IT IT CREATED A CHANGE OF STATE NOT REQUIRED
	//else if (isSprinting && _currentSpeed < dataAsset->maxRunSpeed)
	//{
	//	//isSprinting = false;
	//	EStateBaihu _newState = _currentSpeed > dataAsset->maxWalkSpeed ? EStateBaihu::RUN : _currentSpeed < 10.0f ? EStateBaihu::IDLE : EStateBaihu::WALK;
	//	//LOG_CUSTOM_TIME("ENFAITE CEST LA QUE JE RUN STATE", FColor::Cyan, 0.5f);
	//	//character->SetStateOfBaihu(_newState);
	//}

	//CROUCH/SLIDE
	if (useCrouchOrSlide)
	{
		if (inSlide)
		{
			MaxWalkSpeed = dataAsset->maxSlideSpeed;
			//FRAME_LOG_CUSTOM("Slide SPEED", Cyan);
			return;
		}

		MaxWalkSpeed = dataAsset->maxCrouchSpeed;
		//FRAME_LOG_CUSTOM("Crouch SPEED", Cyan);
		return;
	}

	//RUN
	else if (currentTimeBeforeRunning >= dataAsset->timeBeforeRunning || _currentSpeed > dataAsset->maxWalkSpeed)
	{
		MaxWalkSpeed = dataAsset->maxRunSpeed;
		//FRAME_LOG_CUSTOM("RUN SPEED", Yellow);
		if (stateRun) return;
		character->SetStateOfBaihu(RUN);
		//UKSL::PrintString(OWNER, "STATE RUN ", true, true, FLinearColor::Red, 10.0f);
		stateRun = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;
		//return;
	}

	//WALK
	//if (!isSprinting && (_currentSpeed <= dataAsset->maxWalkSpeed && _currentSpeed != 0.0f && currentTimeBeforeRunning < dataAsset->timeBeforeRunning))
	if (_currentSpeed <= dataAsset->maxWalkSpeed && _currentSpeed != 0.0f && currentTimeBeforeRunning < dataAsset->timeBeforeRunning)
	{
		//FRAME_LOG_CUSTOM("WALK SPEED", Green);

		currentTimeBeforeRunning += _deltatime;
		MaxWalkSpeed = dataAsset->maxWalkSpeed;
		if (stateWalk) return;
		character->SetStateOfBaihu(WALK);
		stateWalk = true;
		stateRun = false;
		stateIdle = false;
		stateStomp = false;
		stateSprint = false;
		return;
	}

	//IDLE
	else if (_currentSpeed == 0.0f)
	{
		if (stateIdle) return;
		character->SetStateOfBaihu(IDLE);
		stateIdle = true;
		stateRun = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;
		//return;
	}

	currentTimeBeforeRunning = 0.0f;*/

	//V2
	//FRAME_LOG_CUSTOM("currentSpeedLevel = " + FString::SanitizeFloat(currentSpeedLevel), Green);
	if (currentSpeedLevel < 0.0f)
		currentSpeedLevel = 0.0f;
	if (currentSpeedLevel > 3.0f)
		currentSpeedLevel = 3.0f;

	//CROUCH/SLIDE
	if (useCrouchOrSlide)
	{
		if (inSlide)
		{
			//FRAME_LOG_CUSTOM("Slide SPEED", Cyan);
			MaxWalkSpeed = dataAsset->maxSlideSpeed;
			return;
		}

		//FRAME_LOG_CUSTOM("Crouch SPEED", Cyan);
		MaxWalkSpeed = dataAsset->maxCrouchSpeed;
		return;
	}

	if(!inSlide)
		character->SetStateOfBaihu(AnalyseStateBySpeed());

	//if (useToggleSprint)
	//{
	//	if (currentSpeedLevel == 0.0f)
	//	{
	//		//FRAME_LOG_CUSTOM("IDLE SPEED TOGGLE", Green);
	//		if (Velocity.Length() >= 10.0f)
	//			currentSpeedLevel = 1.0f;
	//		if (stateIdle) return;
	//		//character->SetStateOfBaihu(IDLE);
	//		stateIdle = true;
	//		stateRun = false;
	//		stateWalk = false;
	//		stateStomp = false;
	//		stateSprint = false;
	//
	//	}
	//	else if (currentSpeedLevel == 1.0f)
	//	{
	//		//FRAME_LOG_CUSTOM("WALK SPEED TOGGLE", Green);
	//		if (Velocity.Length() <= 10.0f)
	//			currentSpeedLevel = 0.0f;
	//		MaxWalkSpeed = dataAsset->maxWalkSpeed;
	//		if (stateWalk) return;
	//		//character->SetStateOfBaihu(WALK);
	//		stateWalk = true;
	//		stateRun = false;
	//		stateIdle = false;
	//		stateStomp = false;
	//		stateSprint = false;
	//	}
	//	else if (currentSpeedLevel == 2.0f)
	//	{
	//		currentSpeedLevel = 3.0f;
	//	}
	//	else if (currentSpeedLevel == 3.0f)
	//	{
	//		//FRAME_LOG_CUSTOM("SPRINT SPEED TOGGLE", Red);
	//		MaxWalkSpeed = dataAsset->maxSprintSpeed;
	//		if (stateSprint)return;
	//		//character->SetStateOfBaihu(SPRINT);
	//		stateSprint = true;
	//		stateIdle = false;
	//		stateWalk = false;
	//		stateStomp = false;
	//		stateRun = false;
	//	}
	//	return;
	//}


	if (currentSpeedLevel == 0.0f)
	{
		//FRAME_LOG_CUSTOM("IDLE SPEED", Green);
		if (Velocity.Length() >= 10.0f)
			currentSpeedLevel = 1.0f;
		if (stateIdle) return;
		//character->SetStateOfBaihu(IDLE);
		stateIdle = true;
		stateRun = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;

	}
	else if (currentSpeedLevel == 1.0f)
	{
		//FRAME_LOG_CUSTOM("WALK SPEED", Green);
		if (Velocity.Length() <= 10.0f)
			currentSpeedLevel = 0.0f;
		MaxWalkSpeed = dataAsset->maxWalkSpeed;
		if (stateWalk) return;
		//character->SetStateOfBaihu(WALK);
		stateWalk = true;
		stateRun = false;
		stateIdle = false;
		stateStomp = false;
		stateSprint = false;
	}
	else if (currentSpeedLevel == 2.0f)
	{
		//FRAME_LOG_CUSTOM("RUN SPEED", Yellow);
		MaxWalkSpeed = dataAsset->maxRunSpeed;
		if (stateRun) return;
		//character->SetStateOfBaihu(RUN);
		stateRun = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;
	}
	else if (currentSpeedLevel == 3.0f)
	{
		//FRAME_LOG_CUSTOM("SPRINT SPEED", Red);
		MaxWalkSpeed = dataAsset->maxSprintSpeed;
		if (stateSprint)return;
		//character->SetStateOfBaihu(SPRINT);
		stateSprint = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateRun = false;
	}
}

void UPlayerMovementComponent::UpdateAccelerationAndDecceleration()
{
	if (!dataAsset)return;
	if (!dataAsset->accelerationOnSpeedCurve)return;
	float _currentSpeed = Velocity.Length();
	MaxAcceleration = dataAsset->accelerationOnSpeedCurve->GetFloatValue(_currentSpeed);

	if ((inSlide && _currentSpeed > dataAsset->maxWalkSpeed) || useBrake)return;
	BrakingDecelerationWalking = dataAsset->curveDecelerationOnSpeed->GetFloatValue(_currentSpeed);
}

void UPlayerMovementComponent::UpdateSprint()
{
	if (!isSprinting)return;
	if (!dataAsset)return;
	if (Velocity.Length() <= dataAsset->maxWalkSpeed)
	{
		//isSprinting = false;
		MaxWalkSpeed = dataAsset->maxWalkSpeed;
		return;
	}
}

void UPlayerMovementComponent::UpdateSlideInSlope()
{
	if (!dataAsset)return;
	if (!useCrouchOrSlide || !inSlide)return;
	if (Velocity.Length() <= dataAsset->maxWalkSpeed)
	{
		LOG("NoSpeed !!!!!!!!!!!");
		StopSliding();
		return;
	}

	if (!infiniteSlide)
	{
		float _timeRemaning = WORLD->GetTimerManager().GetTimerRemaining(timerSlideDuration);
		FRAME_LOG(FString::SanitizeFloat(_timeRemaning));
		if (_timeRemaning<=-1.0f)
		{
			StopSliding();
			return;
		}
	}

	if (useSlideFX && !currentSlideFX && IsMovingOnGround())
	{
		currentSlideFX = UNiagaraFunctionLibrary::SpawnSystemAttached(slideFX, character->GetRootComponent(), "M_Spine_01_jnt", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);
		LOG("SpawnSlideFX");
	}
	if (currentSlideFX && !IsMovingOnGround())
	{
		currentSlideFX->Deactivate();
		currentSlideFX->DestroyInstance();
		currentSlideFX = nullptr;
	}


	FHitResult _result;
	FHitResult _result2;

	FVector _fwd = character->GetActorForwardVector() * 50.0f;
	bool _hitground = UKSL::LineTraceSingle(WORLD, GetActorLocation()- _fwd + FVector(0.0f, 0.0f, 50.0f), GetActorLocation() - FVector(0.0f, 0.0f, 150.0f) - _fwd, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	bool _hitground2 = UKSL::LineTraceSingle(WORLD, GetActorLocation() + _fwd + FVector(0.0f, 0.0f, 50.0f), GetActorLocation() - FVector(0.0f, 0.0f, 150.0f) + _fwd, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result2, true);


	if (!_hitground || !_hitground2)return;

	float _slopeDegre = GetSlopeAngle(_result.ImpactNormal);
	_slopeDegre = _result.ImpactPoint.Z > _result2.ImpactPoint.Z ? -_slopeDegre : _slopeDegre;

	infiniteSlide = _slopeDegre < maxDegreForInfinitSlide;
	//if (_slopeDegre >= maxDegreForInfinitSlide)return;
	//FRAME_LOG("slope degere : " + FString::SanitizeFloat(_slopeDegre));

	/*if (!useCrouchOrSlide || !inSlide)return;
	if (!dataAsset)return;
	FHitResult _result;

	bool _onGround = LineTrace(_result, GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, -150.0f), dataAsset->objectCanGetUpLayer);

	FVector _normal = _result.Normal;

	FVector _pos;
	FVector _fwd;
	bool _hit = false;
	FVector _direction = GetGroundPositionAndPositionForward(_hit, character->GetActorLocation(), character->GetActorLocation() + character->GetActorForwardVector() * 100.0f, _pos, _fwd);

	if (!dataAsset->rotateWithTheSlope)
	{
		_normal = FVector::CrossProduct(_direction, character->GetActorRightVector());
		_normal.Normalize();
	}
		//_normal = _result.Normal;

	if (!_onGround)return;
	float _outSlopPitch;
	float _outSlopRoll;
	UKismetMathLibrary::GetSlopeDegreeAngles(FVector::RightVector, _normal, FVector::UpVector, _outSlopPitch, _outSlopRoll);
	float _slopeDegre = FMath::Abs(_outSlopPitch + _outSlopRoll);
	_slopeDegre = _pos.Z > _fwd.Z ? -_slopeDegre : _slopeDegre;


	//FRAME_LOG_CUSTOM("Current Slope Degere : " + FString::SanitizeFloat(_slopeDegre), Yellow);

	bool _timerDurationIsPaused = GetWorld()->GetTimerManager().IsTimerPaused(timerSlideDuration);
	if (FMath::Abs(_slopeDegre) >= dataAsset->minDegreForUnlimitedSlide && !_timerDurationIsPaused)
	{
		GetWorld()->GetTimerManager().PauseTimer(timerSlideDuration);
	}
	else if (FMath::Abs(_slopeDegre) < dataAsset->minDegreForUnlimitedSlide && !_timerDurationIsPaused)
	{
		GetWorld()->GetTimerManager().UnPauseTimer(timerSlideDuration);
	}

	//if (_slopeDegre <= 5.0f)return; // 0.025f
	FVector _floorInfluence = CalculeFloorInfluence(_normal);
	_floorInfluence *= FVector(25.0f, 25.0f, 250000.0f);

	if (_slopeDegre < 0.0f)
	{
		const FRotator& _rotation = character->GetActorRotation();
		const FVector& _rightVector = UKismetMathLibrary::GetRightVector(_rotation);
		_floorInfluence += FVector(character->GetActorRightVector() * movementInput.Y * dataAsset->speedSlideMovement);
	}


	// If the slope is too steep, the influence of the ground is too strong and propels me too violently.
	// If we put FVector(0.0f) in LaunchCharacter, the character stops, and if we remove LaunchCharacter,
	// the character continues to slide, but not according to the slope.
	if (!character)return;
	if (Velocity.Length() < dataAsset->maxSlideSpeed && (_slopeDegre > -25.0f && _slopeDegre != 0.0f && _slopeDegre < 25.0f))
	{
		character->LaunchCharacter(_floorInfluence, false, false);
	}
	else if (Velocity.Length() > dataAsset->maxSlideSpeed)
	{
		FVector _tempSpeed = Velocity;
		_tempSpeed.Normalize();
		Velocity = _tempSpeed * dataAsset->maxSlideSpeed;
	}

	character->SetStateOfBaihu(SLIDE);
	if (!dataAsset->rotateWithTheSlope)return;

	UKismetMathLibrary::GetSlopeDegreeAngles(character->GetActorRightVector(), _normal, character->GetActorUpVector(), _outSlopPitch, _outSlopRoll);
	FRotator _newRot = UKismetMathLibrary::FindLookAtRotation(GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + (Velocity * 2.0f));
	character->SetActorRotation(FRotator(_outSlopPitch, _newRot.Yaw, character->GetActorRotation().Roll));*/
}

void UPlayerMovementComponent::UpdateLastVelocity()
{
	if (!character)return;
	if (character->GetDashComponent() && character->GetDashComponent()->GetInDash()) return;
	if (character->GetStompComponent() && character->GetStompComponent()->GetInStomp()) return;
	if (character->GetPropulsionComponent() && character->GetPropulsionComponent()->GetInPropulse()) return;
	if (character->GetAgilityComponent()->GetInAgility())return;
	lastVelocity = Velocity;
}

void UPlayerMovementComponent::UpdateTreeGravity()
{
	if (!character || !tree)return;
	if (!dataAsset)return;
	if (!useTreeGravity)
	{
		if (GetGravityDirection() == DefaultGravityDirection)return;
		FVector _newGravityDirection = FMath::VInterpTo(GetGravityDirection(), DefaultGravityDirection, DELTATIME, 5.0f);
		SetGravityDirection(_newGravityDirection);
		return;
	}

	FHitResult _result;
	bool _hit = LineTrace(_result, character->GetActorLocation(), character->GetActorLocation() + character->GetActorUpVector() * dataAsset->checkGravityDistance, dataAsset->treeGravityLayer);
	FVector _newGravityDirection = FVector(0.0f);
	if (_hit)
	{
		_newGravityDirection = -_result.ImpactNormal;
		if (!character->CanJump())
		{
			FVector _newVelocity = FMath::VInterpTo(Velocity, _newGravityDirection, DELTATIME, 2.0f);
			Velocity = _newVelocity;
		}
	}

	if (!_hit)
	{
		_hit = LineTrace(_result, character->GetActorLocation(), tree->GetActorLocation(), dataAsset->treeGravityLayer);
		_newGravityDirection = _result.ImpactPoint - character->GetActorLocation();
		_newGravityDirection.Normalize();
	}

	if (character->GetAgilityComponent()->GetInAgility()) return;
	_newGravityDirection = FMath::VInterpTo(GetGravityDirection(), _newGravityDirection, DELTATIME, 10.0f);
	SetGravityDirection(_newGravityDirection);
	
	float _directionYaw = 0;
	_directionYaw = UKML::Lerp(character->GetControlRotation().Yaw, FMath::Abs(_newGravityDirection.Rotation().Yaw), DELTATIME);
	//character->GetController()->Rotation
	const FRotator& _playerView = character->GetControlRotation();

	//_newGravityDirection.Rotation().
//	UKML::Lerp()
	//yawGravity = _newGravityDirection.Rotation().Yaw;
	pitchGravity = _newGravityDirection.Rotation().Pitch;
	yawGravity = _newGravityDirection.Rotation().Yaw;
	rollGravity = _newGravityDirection.Rotation().Roll;
	yawGravity += (xValue * 5);
	const FRotator& _newRotation = FRotator(/*pitchGravity + pitchScale*/ character->GetActorForwardVector().Rotation().Pitch
		/*movementInput.X*/, yawGravity, rollGravity);
	//if(!_playerView)
	const FRotator& _rotationTree = UKML::RLerp(_playerView, _newRotation, 0.06f, true);
	character->GetController()->SetControlRotation(_rotationTree);

	//character->AddControllerYawInput(xValue);

	//FMath
	//FRAME_LOG_CUSTOM("Gravity Yaw " + FString::SanitizeFloat(FMath::Abs(_newGravityDirection.Rotation().Yaw)), Orange);
	//FRAME_LOG_CUSTOM("X Value" + FString::SanitizeFloat(xValue), Purple);
	//FRAME_LOG_CUSTOM("Control Rotation Yaw " + FString::SanitizeFloat(character->GetControlRotation().Yaw), Green);
	//character->GetCamera()->GetCameraManager()->ClampPitchTarget(-20, 10);
	character->GetSpringArm()->TargetArmLength = 450;
}

void UPlayerMovementComponent::UpdateJump()
{
	if (!character || JumpHelpToCloseToGround())
	{
		useJumpHelp = false;
		return;
	}
	if (useJumpHelp)return;
	JumpHelp();
}

void UPlayerMovementComponent::RebondCollision()
{
	if (!dataAsset)return;

	if (!character)return;
	if (!canRebondCollision || useCrouchOrSlide|| useTreeGravity)return;
	//TObjectPtr<UBoxComponent> _body = character->GetBodyCollision();
	//if (!_body)return;
	FVector _worldBodyLocation = character->GetActorLocation();// +Velocity * DELTATIME;//_body->GetComponentLocation();
	//_worldBodyLocation = FVector(_worldBodyLocation.X, _worldBodyLocation.Y, (_worldBodyLocation.Z - _body->GetScaledCapsuleHalfHeight()) - 1.0f);
	_worldBodyLocation += dataAsset->rebondCollisionBoxLocalPosition;
	TArray<TObjectPtr<AActor>> _toIgnore;
	FHitResult _result;

	/*hitWall = UKismetSystemLibrary::BoxTraceSingle(
		WORLD,
		_worldBodyLocation,
		_worldBodyLocation,
		dataAsset->rebondCollisionBoxExtent,
		character->GetMesh()->GetComponentRotation(),
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		_toIgnore,
		dataAsset->showDebugRebondCollision ? EDrawDebugTrace::ForOneFrame : EDrawDebugTrace::None,
		_result,
		true
	);*/


	FVector _posToAdd = character->GetActorForwardVector() * dataAsset->rebondCollisionBoxExtent.X;
	/*
	hitWall = UKismetSystemLibrary::SphereTraceSingle(
		WORLD,
		_worldBodyLocation ,//- _posToAdd + character->GetActorForwardVector()*10.0f
		_worldBodyLocation + _posToAdd + character->GetActorForwardVector()*10.0f,
		dataAsset->rebondCollisionBoxExtent.Y,
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		_toIgnore,
		dataAsset->showDebugRebondCollision ? EDrawDebugTrace::ForOneFrame : EDrawDebugTrace::None,
		_result,
		true
	);*/
	FCollisionShape _headShape = FCollisionShape::MakeSphere(30.f);
	FVector _headPos = character->GetMesh()->GetBoneLocation("M_Head_01_jnt") + dataAsset->rebondCollisionBoxLocalPosition;//_worldBodyLocation + _posToAdd + character->GetActorForwardVector() * 10.0f;
	//ECollisionChannel _collisionChannel = UEngineTypes::ConvertToCollisionChannel(UEngineTypes::ConvertToTraceType(ECC_WorldStatic));
	ECollisionChannel _collisionChannel = UEngineTypes::ConvertToCollisionChannel(objectType);
	FCollisionQueryParams _params;
	_params.AddIgnoredActor(character);
	hitWall = WORLD->SweepSingleByChannel(
		_result,
		_headPos,
		_headPos + Velocity* DELTATIME,
		FQuat::Identity,
		_collisionChannel,
		_headShape,
		_params);

	if (dataAsset->showDebugRebondCollision)
	{
		if (!hitWall)
			DrawDebugSphere(GetWorld(), _headPos, 30.f, 12, FColor::Green, false, 0.1f);
		else
		{
			DrawDebugSphere(GetWorld(), _headPos + Velocity * DELTATIME, 30.f, 12, FColor::Red, false, 5.0f);
			FRAME_LOG(_result.ImpactPoint.ToString());
			DrawDebugSphere(GetWorld(), _result.ImpactPoint, 5.0f, 12, FColor::Magenta, false,5.0f);
		}
	}

	if (!hitWall)return;

	FVector _newVelocity = FVector::VectorPlaneProject(Velocity, _result.ImpactNormal);
	//Velocity = FVector(_newVelocity.X, _newVelocity.Y, Velocity.Z);
	Velocity = FVector(_newVelocity.X, _newVelocity.Y, Velocity.Z);

	//V1
	/*
	//float _dist = FVector::Dist(_result.ImpactPoint, character->GetActorLocation());
	//float _dist2 = FVector::Dist(_result.ImpactPoint, character->GetActorLocation() + Velocity);

	//if (_dist < _dist2)return;


	if (Velocity.Length() > dataAsset->maxSprintSpeed)return;

	FVector _toLaunch = _result.ImpactPoint - character->GetActorLocation();
	_toLaunch.Normalize();
	_toLaunch *= -1.0f;
	_toLaunch *= dataAsset->rebondCollisionPower;
	character->LaunchCharacter(_toLaunch, false, false);
	//Velocity = _toLaunch;*/



	//V2
	//LOG(lastValidPos.ToString() + " <= " + character->GetActorLocation().ToString());


	/*FVector _collisionDirection = _result.ImpactPoint - character->GetActorLocation();
	FVector _velocityNormalize =Velocity;
	_velocityNormalize.Normalize();

	FVector _forwardVector = character->GetCamera()->GetForwardVector();
	FVector _rightVector = character->GetCamera()->GetRightVector();
	_velocityNormalize = _forwardVector * movementInput.X + _rightVector * movementInput.Y;
	float _dot = FVector::DotProduct(_velocityNormalize, _collisionDirection);
	LOG(FString::SanitizeFloat(_dot));
	if (_dot <= -1.0f)
	{
		return;
	}

	FRAME_LOG("_push");
	FVector _push = _result.ImpactPoint - character->GetActorLocation();
	_push.Normalize();
	_push *= Velocity.Z;
	Velocity = FVector(_push.X, _push.Y, Velocity.Z);*/

	//FVector _newVelocity = Velocity-(1 + restitution) * (FVector::DotProduct(Velocity, _result.ImpactNormal)) * _result.ImpactNormal;
	//Velocity = FVector(_newVelocity.X, _newVelocity.Y, Velocity.Z);
	

	//LOG(_newVelocity.ToString());
	//character->SetActorRotation(lastValidRot);
	//character->SetActorLocation(lastValidPos);
	//character->SetActorLocation(FVector(lastValidPos.X, lastValidPos.Y, character->GetActorLocation().Z));
	//character->SetActorLocation(character->GetActorLocation()+ FVector::DotProduct(Velocity, _result.ImpactNormal) * _result.ImpactNormal);

}

void UPlayerMovementComponent::UpdateRotationToTheGround()
{
	/*float _slopeDegre = 0.0f;
	FVector _normal = GetNormalOfTheGround(_slopeDegre);
	FRotator _newRot = UKML::MakeRotFromZ(_normal);
	character->SetActorRotation(FRotator(_newRot.Pitch, character->GetActorRotation().Yaw, _newRot.Roll));*/
	if (!dataAsset) return;
	if (useTreeGravity)return;
	if(!IsMovingOnGround())
	{
		character->GetMesh()->SetWorldRotation(FRotator(0.0f, character->GetActorRotation().Yaw, character->GetActorRotation().Roll));
		return;
	}
	//if (crouchOrSlide)return;
	//TObjectPtr<UBoxComponent> _body = character->GetBodyCollision();
	//if (!_body)return;

	/*V1
	
	//TODO If bug again use sphere cast and use the moyen of point

	FHitResult _result;
	FVector _fwd = character->GetActorForwardVector() * 50.0f;
	//bool _hit = LineTrace(_result, GetActorLocation(), GetActorLocation() - FVector(0.0f, 0.0f, 100.0f), dataAsset->groundLayer);
	bool _hit = UKSL::LineTraceSingle(WORLD, GetActorLocation()- _fwd + FVector(0.0f, 0.0f, 50.0f), GetActorLocation() - FVector(0.0f, 0.0f, 100.0f)- _fwd, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (!_hit)
	{
		EndRotationtoTheGround();
		return;
	}

	FHitResult _resultForward;
	//_hit = LineTrace(_resultForward, GetActorLocation() + _fwd, GetActorLocation() - FVector(0.0f, 0.0f, 100.0f) + _fwd, _layer);
	_hit = UKSL::LineTraceSingle(WORLD, GetActorLocation() + _fwd + FVector(0.0f, 0.0f, 50.0f), GetActorLocation() - FVector(0.0f, 0.0f, 100.0f) + _fwd, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _resultForward, true);
	if (!_hit)
	{
		//EndRotationtoTheGround();
		return;
	}

	float _slopeDegre = GetSlopeAngle(_result.ImpactNormal);
	_slopeDegre = _result.ImpactPoint.Z > _resultForward.ImpactPoint.Z ? -_slopeDegre : _slopeDegre;
	//FRAME_LOG("SlopeDegre = " + FString::SanitizeFloat(_slopeDegre));
	if (_slopeDegre > GetWalkableFloorAngle() || _slopeDegre < -GetWalkableFloorAngle())return;

	FVector _slopedirection = _resultForward.ImpactPoint - _result.ImpactPoint;
	_slopedirection.Normalize();
	FRotator _newRot = UKML::FindLookAtRotation(GetActorLocation(), GetActorLocation() + _slopedirection);
	_newRot = FMath::RInterpTo(character->GetActorRotation(), _newRot, DELTATIME, 500.0f);
	//character->SetActorRelativeRotation(_newRot);
	//_body->SetWorldRotation(_newRot);
	character->GetMesh()->SetWorldRotation(_newRot);

	////UKSL::DrawDebugLine(GetWorld(), _result.ImpactPoint, _result.ImpactPoint + (_result.ImpactNormal * 200.0f), FLinearColor::Yellow);
	////FRotator _rot = UKML::FindLookAtRotation(GetActorLocation(), _result.ImpactNormal);
	////FRotator _newRot = _rot - character->GetActorRotation();
	//FVector _pos = character->GetActorLocation();
	//FVector _normal = _result.Normal;
	//FVector _myUp = character->GetActorUpVector();

	//FRotator _alignment = FRotationMatrix::MakeFromZ(_normal).Rotator();
	////_alignment.Yaw = character->GetActorRotation().Yaw;

	////_alignment.Pitch = FMath::Clamp(_alignment.Pitch, -45.0f, 45.0f);
	////_alignment.Roll = FMath::Clamp(_alignment.Roll, -45.0f, 45.0f);

	////character->GetMesh()->SetRelativeRotation(_alignment);
	//character->SetActorRelativeRotation(_alignment);

	*/

	/*//UKSL::DrawDebugLine(GetWorld(), _result.ImpactPoint, _result.ImpactPoint + (_result.ImpactNormal * 200.0f), FLinearColor::Yellow);
	//FRotator _rot = UKML::FindLookAtRotation(GetActorLocation(), _result.ImpactNormal);
	//FRotator _newRot = _rot - character->GetActorRotation();
	FVector _pos = character->GetActorLocation();
	FVector _normal = _result.Normal;
	FVector _myUp = character->GetActorUpVector();

	FRotator _alignment = FRotationMatrix::MakeFromZ(_normal).Rotator();
	//_alignment.Yaw = character->GetActorRotation().Yaw;

	//_alignment.Pitch = FMath::Clamp(_alignment.Pitch, -45.0f, 45.0f);
	//_alignment.Roll = FMath::Clamp(_alignment.Roll, -45.0f, 45.0f);

	//character->GetMesh()->SetRelativeRotation(_alignment);
	character->SetActorRelativeRotation(_alignment);*/

	//V2
	TArray<FHitResult> _resultsAll;
	TArray<FHitResult> _results1;
	TArray<FHitResult> _results2;
	FVector _fwd = character->GetActorForwardVector() ;
	//bool _hit = UKismetSystemLibrary::SphereTraceMulti(WORLD, GetActorLocation() - FVector(0.0f, 0.0f, 50.0f) + _fwd*2.5f, GetActorLocation() + (_fwd * 50.0f) - FVector(0.0f, 0.0f, 50.0f), 5.0f, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _results1, true);
	//bool _hit2 = UKismetSystemLibrary::SphereTraceMulti(WORLD, GetActorLocation() - FVector(0.0f,0.0f,50.0f), GetActorLocation() - (_fwd * 50.0f) - FVector(0.0f, 0.0f, 50.0f) - _fwd * 2.5f, 5.0f, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _results2, true);

	//FVector _down = useCrouchOrSlide ? FVector(0.0f, 0.0f, 20.0f) : FVector(0.0f, 0.0f, 50.0f);
	FVector _down = FVector(0.0f, 0.0f, character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	bool _hit = UKismetSystemLibrary::SphereTraceMultiForObjects(WORLD, GetActorLocation() - _down + _fwd*2.5f, GetActorLocation() + (_fwd * 50.0f) - _down, 5.0f, rotateToTheGroundLayer, false, {}, EDrawDebugTrace::ForOneFrame, _results1, true);
	bool _hit2 = UKismetSystemLibrary::SphereTraceMultiForObjects(WORLD, GetActorLocation() - _down, GetActorLocation() - (_fwd * 50.0f) - _down - _fwd * 2.5f, 5.0f, rotateToTheGroundLayer, false, {}, EDrawDebugTrace::ForOneFrame, _results2, true);
	
	_resultsAll.Append(_results1);
	_resultsAll.Append(_results2);

	if (!_hit&& !_hit2)
	{
		character->GetMesh()->SetWorldRotation(FRotator(0.0f, character->GetActorRotation().Yaw, character->GetActorRotation().Roll));
		return;
	}

	float _count = _resultsAll.Num();
	_count = _count > 20.0f ? 20.0f: _count;
	FVector _normalMoyen =FVector(0.0f);
	for (int _i = 0; _i < _count; _i++)
	{
		if(_resultsAll[_i].bBlockingHit)
			_normalMoyen += _resultsAll[_i].ImpactNormal.GetSafeNormal();
	}
	_normalMoyen /= _count+1;

	DrawDebugLine(WORLD, GetActorLocation(), GetActorLocation() + _normalMoyen * 200.0f, FColor::Red);

	float _pitch = FMath::RadiansToDegrees(FMath::Atan2(FVector::DotProduct(_normalMoyen, character->GetActorForwardVector()),FVector::DotProduct(_normalMoyen, FVector::UpVector)));

	_pitch = FMath::Clamp(_pitch, -40.0f, 40.0f);

	FRotator _newRotation = FRotator(-_pitch, character->GetActorRotation().Yaw, 0.0f);

	FRAME_LOG(FString::SanitizeFloat(_count));
	_newRotation = FMath::RInterpConstantTo(character->GetMesh()->GetComponentRotation(), _newRotation,DELTATIME, rotationToTheGroundSpeed);
	character->GetMesh()->SetWorldRotation(_newRotation);
}

void UPlayerMovementComponent::UpdateDriftAfterSprint()
{
	if (!canDrift)return;
	if (Velocity.Length() <= MaxWalkSpeed)return;

	FVector _currentVelocity = Velocity;
	float _currentSpeed = _currentVelocity.Length();

	FVector _currentDir = _currentVelocity.GetSafeNormal();
	FVector _targetDir = OWNER->GetActorForwardVector();

	FVector _newDir = FMath::Lerp(_currentDir, _targetDir, driftStrength * DELTATIME);
	_newDir.Normalize();

	Velocity = FVector(_newDir.X, _newDir.Y,0.0f) * _currentSpeed + FVector(0.0f,0.0f, Velocity.Z);
}

#pragma endregion

//======Public======

//BaseMovement
void UPlayerMovementComponent::Movement(const FInputActionValue& _value)
{
	if (!dataAsset)return;
	if (!character)return;
	if (TObjectPtr<UPropulsionComponent> _propulsion = character->GetPropulsionComponent())
		if (_propulsion->GetInPropulse())
			_propulsion->MovementPropulsion(_value);
	movementInput = _value.Get < FVector2D>();
	if (!canMove || useBrake)return;
	if (inSlide)
	{
		InSlideMovement(_value);
		return;
	}
	if (isSprinting && !dataAsset->canMoveLeftRight)
	{
		movementInput = FVector2D(movementInput.X, 0.0f);
	}
	//if (hitWall && !useCrouchOrSlide)return;

	//FVector _rightVector = character->GetCamera()->GetRightVector();
	//FVector _forwardVector = character->GetCamera()->GetForwardVector();

	FRotator _rotation = character->GetControlRotation();
	FRAME_LOG(_rotation.ToString());
	FVector _rightVector = UKismetMathLibrary::GetRightVector(FRotator(0, _rotation.Yaw, _rotation.Roll));
	FVector _forwardVector = UKismetMathLibrary::GetForwardVector(FRotator(0, _rotation.Yaw, 0));

	//float _pitch = character->GetControlRotation().Pitch;
	//if (_pitch >= 270.0f && _pitch <= 275.0f)
	//	_forwardVector *= -1.0f;

	if (useTreeGravity)
	{
		if (GetGravityDirection().Dot(DefaultGravityDirection) < 0.9f)
		{
			_forwardVector = FVector::UpVector;
		}
	}

	FVector _move = (_forwardVector * movementInput.X + _rightVector * movementInput.Y);

	if (IsMovingOnGround())
		_move = SpeedRotationResistance(_move);

	if (dataAsset->useCustomAirControl && !IsMovingOnGround() && !hitWall)
	{
		AirControlleCustom(_move);
	}

	//Slow when inverse input
	FVector _vector1 = Velocity;
	FVector _vector2 = _move;
	_vector1.Normalize();
	_vector2.Normalize();
	if (FVector::DotProduct(_vector1, _vector2) < checkTurnBack)
		_move /= 2.0f;
	else
		_move *= speed;


	//bool _hit = LineTrace(_result, character->GetActorLocation() + FVector(0.0f,0.0f,25.0f), character->GetActorLocation() + FVector(_move.X, _move.Y, 25.0f) * 1.5f, dataAsset->groundLayer, true);
	FHitResult _result;
	bool _hit = UKSL::LineTraceSingle(WORLD,
		character->GetActorLocation() + FVector(0.0f, 0.0f, 25.0f),
		character->GetActorLocation() + FVector(_move.X, _move.Y, 25.0f) * 1.0f,
		UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (_hit)
	{
		//Velocity = FVector(0.0f);
		return;
	}
	character->AddMovementInput(_move);

	//_pawn->AddMovementInput(_rightVector, _input.X * speed);
	//_pawn->AddMovementInput(_forwardVector, _input.Y * speed);
}

void UPlayerMovementComponent::MovementCompleted()
{
	movementInput = FVector2D(0.0f);
	currentTimeBeforeRunning = 0.0f;
	currentSpeedLevel = 0.0f;
}

void UPlayerMovementComponent::InSlideMovement(const FInputActionValue& _value)
{
	if (!dataAsset)return;
	if (!character)return;
	if (TObjectPtr<UPropulsionComponent> _propulsion = character->GetPropulsionComponent())
		if (_propulsion->GetInPropulse())
			_propulsion->MovementPropulsion(_value);
	if (!canMove || !inSlide || useBrake)return;
	FVector2D _moveInput = _value.Get < FVector2D>();

	if (Velocity.Length() <= dataAsset->maxWalkSpeed)return;

	float _reduceSpeed = 1.0f;
	if (!infiniteSlide)
		_reduceSpeed = 0.1f;

	FVector _forward = character->GetControlRotation().Vector();
	character->AddMovementInput(_forward * _reduceSpeed);
	character->AddControllerYawInput(inSlideRotationSpeed * _moveInput.Y);
	//character->AddActorWorldRotation(FQuat(0.0f, 0.0f, 1.0f, 0.0f) * inSlideRotationSpeed * _moveInput.Y, true);

}

void UPlayerMovementComponent::Jumping()
{
	onJumpCalled.Broadcast();
	if (!canJump || !character||!character->CanJump())return;
	if (!dataAsset)return;

	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent()) {
		if (_hook->UsingHook())
			return;
	}
	if (useTreeGravity)
	{
		EndTreeGravity();
	}
	onJump.Broadcast();
	// Jump on Speed
	// if (dataAsset->useCurveForJumpZVelocity)
	//	UpdateJumpPower();
	character->Jump();
}

//Jump on Speed
// void UPlayerMovementComponent::UpdateJumpPower()
//{
//	if (!dataAsset && !dataAsset->jumpZVelocityCurve)return;
//	JumpZVelocity = dataAsset->jumpZVelocityCurve->GetFloatValue(Velocity.Length());
//}

void UPlayerMovementComponent::YRotate(const FInputActionValue& _value)
{

	//UKismetSystemLibrary::PrintString(GetWorld(), "Came Input : " + _value.Get<FVector2D>().ToString());
	if (!canRotate)return;
	if (!dataAsset)return;

	TObjectPtr<APawn> _pawn = Cast<APawn>(GetOwner());
	if (!_pawn)return;
	//float _xAxis = inverseXAxisCam ? -_value.Get<FVector2D>().X : _value.Get<FVector2D>().X;
	float _yAxis = inverseYAxisCam ? -_value.Get<FVector2D>().Y : _value.Get<FVector2D>().Y;

	//float _X = isSprinting ? _xAxis * dataAsset->antiResistance : _xAxis;
	//float _Y = isSprinting ? _yAxis * dataAsset->CamResistance : _yAxis;

	bool _isOnHook = false;
	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent()) {
		_isOnHook = _hook->GetHookState() != EHookState::Idle;
	}

	//float _Y = /*((Velocity.Length() > dataAsset->maxRunSpeed) && !inAgility && !_isOnHook) ? _yAxis * dataAsset->CamResistance : */_yAxis; // SAME FIX as XRotate
	float _Y = _yAxis * ySensitivity;

	if (useTreeGravity)
		return;
	if (!character->GetAgilityComponent()->GetInAgility())
	{
		_pawn->AddControllerPitchInput(_Y);
	}
	else
	{
		const FRotator& _controllerRotation = character->GetController()->GetControlRotation();
		const FRotator& _newView = FRotator(_controllerRotation.Pitch - _Y, _controllerRotation.Yaw, _controllerRotation.Roll);
		character->GetController()->SetControlRotation(_newView);
		//_pawn->AddControllerPitchInput(_Y);
	}
	//else
	//{
	//	USpringArmComponent* springArm = character->GetSpringArm();
	//	springArm->AddRelativeRotation(FRotator(_Y, 0, 0));
	//}
}

void UPlayerMovementComponent::XRotate(const FInputActionValue& _value)
{

	//UKismetSystemLibrary::PrintString(GetWorld(), "Came Input : " + _value.Get<FVector2D>().ToString());

	if (!canRotate)return;
	if (!dataAsset)return;


	//TObjectPtr<APawn> _pawn = Cast<APawn>(GetOwner()); => Already Have The Character

	if (!character)return;
	//float _yAxis = inverseYAxisCam ? -_value.Get<FVector2D>().Y : _value.Get<FVector2D>().Y;
	//float _Y = isSprinting ? _yAxis * dataAsset->antiResistance : _yAxis;

	float _xAxis = inverseXAxisCam ? -_value.Get<FVector2D>().X : _value.Get<FVector2D>().X;
	//float _X = isSprinting ? _xAxis * dataAsset->CamResistance : _xAxis;

	bool _isOnHook = false;
	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent()) {
		_isOnHook = _hook->GetHookState() != EHookState::Idle;
	}

	//float _X = /*((Velocity.Length() > dataAsset->maxRunSpeed) && !inAgility && !_isOnHook) ? _xAxis * dataAsset->CamResistance : */_xAxis; // FIX the camera to rotate normally when holding shift but not moving after running
	float _X = _xAxis * xSensitivity;
	xValue = _X;

	if (useTreeGravity)
		return;
	//if (useTreeGravity)
	//{
	//float _directionYaw = 0;
	//_directionYaw = UKML::Lerp(character->GetControlRotation().Yaw, newGravityDirection.Rotation().Yaw + _X, 0.05f);
	//character->GetController()->SetControlRotation(FRotator(character->GetControlRotation().Pitch,  newGravityDirection.Rotation().Yaw + _X, newGravityDirection.Rotation().Roll));
	//return;
	//}
	if (character->GetSpringArm()->bUsePawnControlRotation)
	{
		character->AddControllerYawInput(_X);
	}
	else
	{
		const FRotator& _controllerRotation = character->GetControlRotation();
		const FRotator& _newView = FRotator(character->GetControlRotation().Pitch, character->GetControlRotation().Yaw + _X, character->GetControlRotation().Roll);
		character->GetController()->SetControlRotation(_newView);
	}

	//else
	//{
	//	USpringArmComponent* springArm = character->GetSpringArm();
	//	springArm->AddRelativeRotation(FRotator(0, _X, 0));
	//}
//	_pawn->AddControllerPitchInput(_Y);
}

void UPlayerMovementComponent::SingleCallMove(const FInputActionValue& _value)
{
	FVector2D _dir = _value.Get<FVector2D>();
	if (_dir.Y < 0.0f)
		onMoveLeft.Broadcast();
	if (_dir.Y > 0.0f)
		onMoveRight.Broadcast();
}

void UPlayerMovementComponent::AirControlleCustom(const FVector& _move)
{
	if (!dataAsset || useTreeGravity)return;

	FHitResult _result;
	bool _hit = UKSL::LineTraceSingle(WORLD,
		character->GetActorLocation() + FVector(0.0f, 0.0f, 25.0f),
		character->GetActorLocation() + FVector(_move.X* speed, _move.Y* speed, 25.0f) * 1.10f,
		UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (_hit)
	{
		//Velocity = FVector(0.0f);
		return;
	}

	FVector _newMove = FVector(_move.X, _move.Y, 0.0f);
	if (Velocity.Length() >= MaxWalkSpeed)
	{
		FVector _normalizeMove = _newMove;
		_normalizeMove.Normalize();
		FVector _normalizeVelocity = Velocity;
		_normalizeVelocity.Normalize();
		float _dot = FVector::DotProduct(_normalizeMove, _normalizeVelocity);
		if (_dot > 0.2f)return;
	}

	if (TObjectPtr<UHookComponent> _hookComponent = character->GetHookComponent())
		if (_hookComponent->GetHookState() != EHookState::Idle)
		{
			AddForce(_newMove * dataAsset->airControllPowerInHook * 1000.0f);
			return;
		}

	float _airControllCurrentPower = dataAsset->airControllPower;
	if (dataAsset->curveAirControllPower)
		_airControllCurrentPower = dataAsset->curveAirControllPower->GetFloatValue(Velocity.Length());

	AddForce(_newMove * _airControllCurrentPower * 1000.0f);
}

//Sprint
void UPlayerMovementComponent::StartSprint()
{
	if (!character || useCrouchOrSlide || Velocity.Length() <= 0.0f || !canSprint)return;

	if (useToggleSprint)
	{
		if (isSprinting)
		{
			isSprinting = false;
			//if(currentSpeedLevel >= 2.0f)
			//	currentSpeedLevel -= 1.0f;
			currentSpeedLevel = 0.0f;
			return;
		}
	}

	if (isSprinting && !useToggleSprint)return;
	if (!dataAsset)return;
	if (Velocity.Length() > dataAsset->maxSprintSpeed - 500.0f)return;
	isSprinting = true;
	if(useToggleSprint)
		currentSpeedLevel = 3.0f;
	else
		currentSpeedLevel += 1.0f;
	stateRun = false;
	if (!character->CanJump())return; // to prevent looping sprints in the air

	MaxWalkSpeed = dataAsset->maxSprintSpeed;

	FVector _pos;
	FVector _fwd;
	bool _hit;
	FVector _direction = GetGroundPositionAndPositionForward(_hit, character->GetActorLocation(), character->GetActorLocation() + character->GetActorForwardVector() * 100.0f, _pos, _fwd);
	if (!_hit)return;
	_direction.Normalize();
	if (!useTreeGravity)
	{
		onSprint.Broadcast();
		character->LaunchCharacter(_direction * dataAsset->sprintStartPower, false, false);
	}
}

void UPlayerMovementComponent::TriggeredSprint()
{
	if (useToggleSprint)return;
	if (Velocity.Length() > dataAsset->maxWalkSpeed && currentSpeedLevel == 2)
	{
		currentSpeedLevel = 3;
	}
}

void UPlayerMovementComponent::StopSprint()
{
	if (useToggleSprint)return;
	isSprinting = false;
	if (!useToggleSprint && currentSpeedLevel >= 3.0f)
		currentSpeedLevel -= 1.0f;
}

//Crouch/Slide
void UPlayerMovementComponent::Crouching()
{
	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent()) {
		if (_hook->UsingHook())
			return;
	}

	if (!useToggleCrouchSlide || !useCrouchOrSlide )
		StartCrouching();
	else if (useToggleCrouchSlide && useCrouchOrSlide)
		StopCrouching();

}

void UPlayerMovementComponent::EndCrouching()
{
	if (useToggleCrouchSlide)return;
	StopCrouching();
}

void UPlayerMovementComponent::StartTreeGravity(AGravityTree* _tree)
{
	if (!canTreeGravity)return;
	useTreeGravity = true;
	tree = _tree;
	GravityScale = tree->GetGravityForce();
}

void UPlayerMovementComponent::EndTreeGravity()
{
	
	useTreeGravity = false;
	if (tree)
	{
		tree->SetActivate(false);
		tree = nullptr;
	}
	SetGravityDirection(DefaultGravityDirection);
	GravityScale = 1;

}

void UPlayerMovementComponent::StartBrake()
{
	if (!canBrake)return;
	if (!dataAsset)return;
	
	if (!IsMovingOnGround())
		return;
	useBrake = true;
	currentSpeedLevel -= 1.0f;
	character->SetStateOfBaihu(BRAKE);
	BrakingDecelerationWalking = dataAsset->brakePower;
}

void UPlayerMovementComponent::EndBrake()
{
	useBrake = false;
	character->SetStateOfBaihu(AnalyseStateBySpeed());
}

//======Private======

bool UPlayerMovementComponent::LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _showDebug)
{
	bool _hit = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_start,
		_end,
		_layer,
		false,
		TArray<AActor*>(),
		_showDebug ? EDrawDebugTrace::ForOneFrame : EDrawDebugTrace::None,
		_result,
		true);

	return _hit;
}

bool UPlayerMovementComponent::SphereTrace(TArray<FHitResult>& _result, FVector _start, FVector _end, float _radius, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _showDebug)
{

	bool _hit = UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(),
		_start,
		_end,
		_radius,
		_layer,
		false,
		TArray<AActor*>(),
		_showDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		_result,
		true);
	return _hit;
}

void UPlayerMovementComponent::JumpHelp()
{
	if (!canJumpHelp || useCrouchOrSlide || !character || JumpHelpToCloseToGround())return;
	if (!dataAsset)return;
	FHitResult _result;
	FVector _ledgeStart = character->GetActorLocation() - FVector(0.0f, 0.0f, dataAsset->offsetZJumpHelp);
	FVector _ledgeEnd = _ledgeStart + (character->GetActorForwardVector() * dataAsset->sizeDetectionWall);
	bool _hit = LineTrace(_result, _ledgeStart, _ledgeEnd, dataAsset->groundLayer);
	if (!_hit)return;
	JumpCheckWallHeight(_result.GetActor(), _result.ImpactPoint);
}

void UPlayerMovementComponent::JumpCheckWallHeight(TObjectPtr<AActor> _wall, FVector _wallImpactPoint)
{
	if (!character)return;
	if (!dataAsset)return;

	FVector _min = _wallImpactPoint + FVector(0.0f, 0.0f, dataAsset->recoveryDistanceMin);
	TArray<FHitResult>_results;
	bool _hit = SphereTrace(_results, _min, _min, 1.0f, dataAsset->groundLayer);

	FVector _newLoc = character->GetActorLocation();
	if (_hit)
	{
		FVector _max = _wallImpactPoint + FVector(0.0f, 0.0f, dataAsset->recoveryDistanceMax);
		_hit = SphereTrace(_results, _max, _max, 1.0f, dataAsset->groundLayer);
		useJumpHelp = true;
		if (_hit)return;

		_newLoc = JumpCalculeLedgeLoc(_wall, dataAsset->recoveryDistanceMax, _wallImpactPoint);

		//character->SetActorLocation(FVector(character->GetActorLocation().X, character->GetActorLocation().Y, _newLoc.Z));
		//character->SetActorLocation(_newLoc);
		Velocity = (character->GetActorForwardVector() * lastVelocity.Length()) * (1 - dataAsset->looseSpeedFactor);
		//return;
	}
	else
	{
		_newLoc = JumpCalculeLedgeLoc(_wall, dataAsset->recoveryDistanceMin, _wallImpactPoint);
	}


	FVector _worldBodyLocation = _newLoc;
	TArray<TObjectPtr<AActor>> _toIgnore;
	FHitResult _result;

	_hit = UKismetSystemLibrary::BoxTraceSingle(
		WORLD,
		_worldBodyLocation,
		_worldBodyLocation,
		FVector(70.0f, 25.0f, 50.0f),
		character->GetMesh()->GetComponentRotation(),
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		_toIgnore,
		EDrawDebugTrace::None,
		_result,
		true);

	if (_hit)return;

	character->SetActorLocation(FVector(character->GetActorLocation().X, character->GetActorLocation().Y, _newLoc.Z));
	//character->SetActorLocation(_newLoc);
	LOG("JUMP HELP");
	useJumpHelp = true;
}

bool UPlayerMovementComponent::JumpHelpToCloseToGround()
{
	if (!dataAsset)return true;

	FHitResult _result;
	FVector _start = character->GetActorLocation();
	FVector _end = _start - (FVector::UpVector * dataAsset->sizeDetectionGround);
	bool _hit = LineTrace(_result, _start, _end, dataAsset->groundLayer);
	return _hit;
}

FVector UPlayerMovementComponent::JumpCalculeLedgeLoc(TObjectPtr<AActor> _wall, float _height, FVector _wallImpactPoint)
{
	if (!character)return FVector(0.0f);
	FVector _loc = _wallImpactPoint - character->GetActorLocation();
	_loc.Normalize();
	_loc.Z = _height;
	_loc *= FVector(90.0f, 90.0f, 1.0f);
	_loc += character->GetActorLocation();
	return _loc;
}

FVector UPlayerMovementComponent::VectorAgility()
{
	const FVector& _vectorAgility = FVector(character->GetActorForwardVector().X, character->GetActorForwardVector().Y, FVector::UpVector.Z);

	return _vectorAgility;
}

void UPlayerMovementComponent::EndRotationtoTheGround()
{
	if (!character)return;
	TObjectPtr<USkeletalMeshComponent> _body = character->GetMesh();
	if (!_body)return;
	if (_body->GetRelativeRotation().Pitch != 0.0f)
	{
		FRotator _newRot = character->GetActorRotation();
		_newRot.Pitch = 0.0f;
		_body->SetWorldRotation(_newRot);
	}
}

float UPlayerMovementComponent::GetSlopeAngle(FVector _slopeNormal)
{
	float _outSlopPitch;
	float _outSlopRoll;
	UKismetMathLibrary::GetSlopeDegreeAngles(FVector::RightVector, _slopeNormal, FVector::UpVector, _outSlopPitch, _outSlopRoll);
	float _slopeDegre = FMath::Abs(_outSlopPitch + _outSlopRoll);
	return _slopeDegre;
}

FVector UPlayerMovementComponent::SpeedRotationResistance(const FVector& _move)
{
	if(!character || !dataAsset)return _move;
	if(TObjectPtr<UAgilityComponent> _agility = character->GetAgilityComponent())
		if(_agility->GetInAgility())
			return _move;
	if(!haveSpeedResistance || !dataAsset->curveSpeedRotationResistance || !IsMovingOnGround())return _move;
	FVector _velocityNormalized = Velocity;
	_velocityNormalized.Normalize();
	float _speedRotation = dataAsset->curveSpeedRotationResistance->GetFloatValue(Velocity.Length());
	FVector _movement = FMath::VInterpConstantTo(_velocityNormalized, _move, 0.03f, _speedRotation);
	//FVector _movement = FMath::VInterpConstantTo(_velocityNormalized, _move, Deltatime, dataAsset->curveSpeedRotationResistance->GetFloatValue(Velocity.Length()));

	return _movement;
}

TEnumAsByte<EStateBaihu> UPlayerMovementComponent::AnalyseStateBySpeed()
{
	float _velocity = Velocity.Length();
	if (_velocity > dataAsset->maxWalkSpeed)
	{
		if (_velocity > dataAsset->maxRunSpeed)
		{
			return EStateBaihu::SPRINT;
		}
		return EStateBaihu::RUN;
	}

	if(_velocity <= 10.0f)
		return EStateBaihu::IDLE;
	return EStateBaihu::WALK;
}

void UPlayerMovementComponent::SetXSensitivity(float _value)
{
	xSensitivity = _value;
}

void UPlayerMovementComponent::SetYSensitivity(float _value)
{
	ySensitivity = _value;
}

#pragma region Crouch/Slide

void UPlayerMovementComponent::StartCrouching()
{
	if (!dataAsset)return;
	if (!character)return;
	float _curentSpeed = Velocity.Length();
	if ((!canCrouch && _curentSpeed < dataAsset->maxWalkSpeed) || (!canSlide && _curentSpeed > dataAsset->maxWalkSpeed))return;
	onStartCrouch.Broadcast();
	//LOG_CUSTOM("Crouch", Blue);
	useCrouchOrSlide = true;
	getUp = false;
	inSlide = Velocity.Length() > dataAsset->maxWalkSpeed;

	MaxWalkSpeed = dataAsset->maxCrouchSpeed;
	if (inSlide)
	{
		if (useSlideFX && slideFX)
		{
			currentSlideFX = UNiagaraFunctionLibrary::SpawnSystemAttached(slideFX, character->GetRootComponent(), "M_Spine_01_jnt", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);
			LOG("SpawnSlideFX");
		}
		BrakingDecelerationWalking = dataAsset->slideDeceleration;
		TIMER(GetWorld(), timerSlideDuration, { if (!infiniteSlide)StopSliding(); }, dataAsset->slideDuration);
		character->SetStateOfBaihu(EStateBaihu::SLIDE);
		 
	}
	else
	{
		character->SetStateOfBaihu(CROUCH);
	}
	//LOG("TIMER_LOOP TransitionStandingCrouch");

	TIMER_LOOP(GetWorld(), timerTransitionStandingCrouch, TransitionStandingCrouch(), DELTATIME, DELTATIME);
}

void UPlayerMovementComponent::TransitionStandingCrouch()
{
	if (!dataAsset)return;
	if (!character) return;
	if (character->GetStompComponent()->GetInStomp() || character->GetDashComponent()->GetInDash())return;
	//LOG("TransitionStandingCrouch");

	float _currentSize = character->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

	float _targetSize = (useCrouchOrSlide && !getUp) ? dataAsset->crouchCapsuleHalfHeight : initialCapsulHalfHeight;
	if (_targetSize < character->GetCapsuleComponent()->GetUnscaledCapsuleRadius())
		_targetSize = character->GetCapsuleComponent()->GetUnscaledCapsuleRadius();

	if (useCrouchOrSlide  && FMath::IsNearlyEqual(_currentSize, _targetSize, 0.0f))
	{
		//LOG("CLEAR_TIMER TransitionStandingCrouch");
		CLEAR_TIMER(timerTransitionStandingCrouch);
		return;
	}

	float _newHalfHeight = FMath::FInterpConstantTo<float>(_currentSize, _targetSize, DELTATIME, dataAsset->speedLerpCrouchSlide);

	character->GetCapsuleComponent()->SetCapsuleHalfHeight(_newHalfHeight);
}

void UPlayerMovementComponent::StopCrouching()
{
	//LOG("StopCrouching");
	if (!dataAsset)return;
	
	useCrouchOrSlide = !CanGetUP();
	getUp =CanGetUP();
	if (!getUp)
	{
		if(!GetWorld()->GetTimerManager().IsTimerActive(timerCanNotGetUp))
			TIMER_LOOP(WORLD, timerCanNotGetUp, StopCrouching(), DELTATIME, DELTATIME)
		return;
	}
	else if (GetWorld()->GetTimerManager().IsTimerActive(timerCanNotGetUp))
		CLEAR_TIMER(timerCanNotGetUp);
	TIMER_LOOP(GetWorld(), timerTransitionStandingCrouch, TransitionStandingCrouch(), DELTATIME, DELTATIME);
	canSlide = false;
	inSlide = false;
	if (currentSlideFX)
	{
		currentSlideFX->Deactivate();
		currentSlideFX->DestroyInstance();
	}
	/*if (character)
	{
		character->SetStateOfBaihu(IDLE);
	}*/
	onEndCrouch.Broadcast();

	GetWorld()->GetTimerManager().ClearTimer(timerSlideDuration);
	if (Velocity.Length() > dataAsset->maxWalkSpeed)
		TIMER(GetWorld(), timerSlideCoolDown, SetSlideEnable(), dataAsset->slideCoolDown);
}

void UPlayerMovementComponent::StopSliding()
{
	inSlide = false;
	if (currentSlideFX)
	{
		currentSlideFX->Deactivate();
		currentSlideFX->DestroyInstance();
	}
	GetWorld()->GetTimerManager().ClearTimer(timerSlideDuration);
}

bool UPlayerMovementComponent::CanGetUP()
{
	if (!character)return false;
	TObjectPtr<USkeletalMeshComponent> _body = character->GetMesh();
	if (!_body)return false;
	if (!dataAsset)return false;

	FHitResult _result;
	FVector _pos = character->GetActorLocation() + FVector(0.0f, 0.0f, 50.0f);
	bool _cannotGetUp = UKismetSystemLibrary::BoxTraceSingle(WORLD,
		_pos,
		_pos,
		dataAsset->boxCanGetUpSize,
		_body->GetComponentRotation(),
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		_result,
		true);
	return !_cannotGetUp;
}

FVector UPlayerMovementComponent::CalculeFloorInfluence(FVector _floorNormal)
{
	if (FVector::UpVector.Equals(FVector(0.0f), 0.0001))return FVector(0.0f);

	FVector _cross1 = FVector::CrossProduct(_floorNormal, FVector::UpVector);
	FVector _cross2 = FVector::CrossProduct(_floorNormal, _cross1);
	_cross2.Normalize(0.0001);
	return _cross2;
}

void UPlayerMovementComponent::SetSlideEnable()
{
	canSlide = true;
	if (character)
		GetWorld()->GetTimerManager().ClearTimer(timerSlideCoolDown);
}

FVector UPlayerMovementComponent::GetGroundPositionAndPositionForward(bool& _hit, FVector _position, FVector _forward, FVector& _groundOnPosition, FVector& _groundOnForward)
{
	if (!dataAsset)return FVector::ZeroVector;
	FHitResult _result;
	bool _touchGround = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_position,
		_position - character->GetActorUpVector() * 150.0f,
		dataAsset->groundLayer,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		_result,
		true);

	if (!_touchGround)return FVector(0.0f);

	FHitResult _result2;
	bool _touchGround2 = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_forward,
		_forward - character->GetActorUpVector() * 150.0f,
		dataAsset->groundLayer,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		_result2,
		true);

	if (!_touchGround2)return FVector(0.0f);

	_hit = _touchGround && _touchGround2;

	_groundOnPosition = _result.ImpactPoint;
	_groundOnForward = _result2.ImpactPoint;

	return _groundOnForward - _groundOnPosition;
}

FVector UPlayerMovementComponent::GetNormalOfTheGround()
{
	float _slopeDegre;
	return GetNormalOfTheGround(_slopeDegre);
}

FVector UPlayerMovementComponent::GetNormalOfTheGround(float& _slopeDegre)
{
	if (!dataAsset)return FVector(0.0f);
	FHitResult _result;

	bool _onGround = LineTrace(_result, GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, -150.0f), dataAsset->objectCanGetUpLayer);

	FVector _normal = _result.Normal;

	FVector _pos;
	FVector _fwd;
	bool _hit = false;
	FVector _direction = GetGroundPositionAndPositionForward(_hit, character->GetActorLocation(), character->GetActorLocation() + character->GetActorForwardVector() * 100.0f, _pos, _fwd);
	_normal = FVector::CrossProduct(_direction, character->GetActorRightVector());
	_normal.Normalize();

	if (!_onGround)return _normal;
	float _outSlopPitch;
	float _outSlopRoll;
	UKismetMathLibrary::GetSlopeDegreeAngles(FVector::RightVector, _normal, FVector::UpVector, _outSlopPitch, _outSlopRoll);
	_slopeDegre = FMath::Abs(_outSlopPitch + _outSlopRoll);
	_slopeDegre = _pos.Z > _fwd.Z ? -_slopeDegre : _slopeDegre;

	return _normal;
}

#pragma endregion



