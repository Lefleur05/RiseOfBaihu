#include "Player/PlayerPawn/Component/PlayerPawnMovementComponent.h"
#include "Component/PlayerMovementComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Curves/CurveFloat.h"
#include "Player/PlayerPawn/PlayerPawn.h"
#include <Kismet/KismetMathLibrary.h>
#include "Camera/CameraPlayerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CustomPlayerCameraManager.h"
#include "Player/DataAsset/PlayerMovementDataAsset.h"
#include "Utility.h"
#include <Kismet/GameplayStatics.h>
#include "Components/BoxComponent.h"
#include "GameFramework/PhysicsVolume.h"

// Sets default values for this component's properties
UPlayerPawnMovementComponent::UPlayerPawnMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerPawnMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void UPlayerPawnMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateGravity();
	UpdateOrientToMovement();
	UpdateMaxSpeed(DeltaTime);
	UpdateAccelerationAndDecceleration();
	UpdateSprint();
	UpdateCrouchSlide(DeltaTime);
	UpdateLastVelocity();
	//UpdateTreeGravity();
	UpdateJump();
	UpdateRotationToTheGround();
	//RebondCollision();


	//Debug
	DebugVariable(DeltaTime);

	if (inAgility)
	{
		FRAME_LOG_CUSTOM(FString::SanitizeFloat(playerPawn->GetControlRotation().Yaw), White);
		//FRAME_LOG_CUSTOM(FString::SanitizeFloat(character->GetControlRotation().Yaw), White);
	}

	
}

void UPlayerPawnMovementComponent::Init()
{
	playerPawn = Cast<APlayerPawn>(GetOwner());
	if (!playerPawn)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	MaxSpeed = dataAsset->maxWalkSpeed;
	/*
	JumpZVelocity = dataAsset->jumpZVelocity;
	character->JumpMaxHoldTime = dataAsset->jumpMaxHoldTime;
	//BrakingDecelerationWalking = dataAsset->walkDecceleration;
	BrakingFrictionFactor = dataAsset->groundFriction;
	AirControl = dataAsset->airControl;
	bOrientRotationToMovement = dataAsset->orientToMovement;
	character->bUseControllerRotationYaw = !dataAsset->orientToMovement;
	startDashVelocity = FVector::Zero();
	*/
	TObjectPtr<UBoxComponent> _body = playerPawn->GetBodyCollision();
	if (!_body)return;
	//_body->SetSimulatePhysics(simulatePhysics);
	//_body->BodyInstance.bLockRotation = lockRotationX || lockRotationY;
	//_body->BodyInstance.bLockXRotation = lockRotationX;
	//_body->BodyInstance.bLockYRotation = lockRotationY;
	initialCapsulHalfHeight = _body->GetUnscaledBoxExtent().Z;
	UKismetSystemLibrary::PrintString(GetWorld(), "UPlayerMovmentComponent::Init");

}

#pragma region Update

void UPlayerPawnMovementComponent::UpdateGravity()
{
	if (!enableGravity)return;

	gravityDirection.Normalize();
	FVector _currentGravityDirection = gravityDirection;
	FHitResult _result;
	bool _hit = UKSL::LineTraceSingle(WORLD, GetActorLocation(), GetActorLocation() - FVector(0.0f, 0.0f, 100.0f), UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForDuration, _result, true);
	if (_hit && !useTreeGravity)
	{
		float DotProduct = FVector::DotProduct(FVector::UpVector, _result.ImpactNormal);
		float AngleInRadians = FMath::Acos(DotProduct);
		float AngleInDegrees = FMath::RadiansToDegrees(AngleInRadians);
		//LOG("FloorAngle" + FString::SanitizeFloat(AngleInDegrees));
		if (AngleInDegrees <= walkableFloorAngle)
		{
			_currentGravityDirection = -_result.ImpactNormal;
		}
	}

	//Velocity += gravityDirection * gravityPower;
	Velocity += _currentGravityDirection * gravityPower;
}

void UPlayerPawnMovementComponent::DebugVariable(float _deltatime)
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (dataAsset->showDebugCurrentDeceleration)
		UKismetSystemLibrary::PrintString(GetWorld(), "currentDeceleration : " + FString::SanitizeFloat(Deceleration), true, false, FColor::Green, _deltatime);
	if (dataAsset->showDebugCurrentAcceleration)
		UKismetSystemLibrary::PrintString(GetWorld(), "currentAcceleration : " + FString::SanitizeFloat(Acceleration), true, false, FColor::Magenta, _deltatime);
	if (dataAsset->showDebugCurrentMaxWalkSpeed)
		UKismetSystemLibrary::PrintString(GetWorld(), "currentMaxWalkSpeed : " + FString::SanitizeFloat(MaxSpeed), true, false, FColor::Red, _deltatime);
	if (dataAsset->showDebugCurrentSpeed)
		UKismetSystemLibrary::PrintString(GetWorld(), "CurrentSpeed : " + FString::SanitizeFloat(Velocity.Length()), true, false, FColor::Blue, _deltatime);

	DrawDebugLine(WORLD, GetActorLocation(), GetActorLocation() + Velocity, FColor::Blue, false, 0.025f, 0.0f, 1.0f);
}

void UPlayerPawnMovementComponent::UpdateMaxSpeed(float _deltatime)
{
	if (!playerPawn)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (!dataAsset->canSwitchInAir && !playerPawn->CanJump())return;

	float _currentSpeed = Velocity.Length();

	if (isSprinting && _currentSpeed >= dataAsset->maxRunSpeed)
	{
		MaxSpeed = dataAsset->maxSprintSpeed;
		FRAME_LOG_CUSTOM("SPRINT SPEED", Red);
		if (stateSprint)return;
		playerPawn->SetStateOfBaihu(EBP_SPRINT);
		stateSprint = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateRun = false;
		return;
	}

	//CROUCH/SLIDE
	else if (useCrouchOrSlide)
	{
		if (inSlide)
		{
			MaxSpeed = dataAsset->maxSlideSpeed;
			FRAME_LOG_CUSTOM("Slide SPEED", Cyan);
			return;
		}

		MaxSpeed = dataAsset->maxCrouchSpeed;
		FRAME_LOG_CUSTOM("Crouch SPEED", Cyan);
		return;
	}

	//RUN
	else if (currentTimeBeforeRunning >= dataAsset->timeBeforeRunning || _currentSpeed > dataAsset->maxWalkSpeed)
	{
		MaxSpeed = dataAsset->maxRunSpeed;

		FRAME_LOG_CUSTOM("RUN SPEED", Yellow);
		if (stateRun) return;
		playerPawn->SetStateOfBaihu(EBP_RUN);
		UKSL::PrintString(OWNER, "STATE RUN ", true, true, FLinearColor::Red, 10.0f);
		stateRun = true;
		stateIdle = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;
		//return;
	}

	//WALK
	if (_currentSpeed <= dataAsset->maxWalkSpeed && _currentSpeed != 0.0f && currentTimeBeforeRunning < dataAsset->timeBeforeRunning)
	{
		FRAME_LOG_CUSTOM("WALK SPEED", Green);

		currentTimeBeforeRunning += _deltatime;
		MaxSpeed = dataAsset->maxWalkSpeed;
		if (stateWalk) return;
		playerPawn->SetStateOfBaihu(EBP_WALK);
		stateWalk = true;
		stateRun = false;
		stateIdle = false;
		stateStomp = false;
		stateSprint = false;
	}

	//IDLE
	else if (_currentSpeed == 0.0f)
	{
		if (stateIdle) return;
		playerPawn->SetStateOfBaihu(EBP_IDLE);
		stateIdle = true;
		stateRun = false;
		stateWalk = false;
		stateStomp = false;
		stateSprint = false;
		//return;
	}

	currentTimeBeforeRunning = 0.0f;
}

void UPlayerPawnMovementComponent::UpdateAccelerationAndDecceleration()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (!dataAsset->accelerationOnSpeedCurve)return;
	float _currentSpeed = Velocity.Length();
	Acceleration = dataAsset->accelerationOnSpeedCurve->GetFloatValue(_currentSpeed);

	if ((useCrouchOrSlide && _currentSpeed > dataAsset->maxWalkSpeed) || movementInput.Length() <= 0.0f || useBrake)return;
	Deceleration = dataAsset->curveDecelerationOnSpeed->GetFloatValue(_currentSpeed);
}

void UPlayerPawnMovementComponent::UpdateSprint()
{
	if (!isSprinting)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (Velocity.Length() <= dataAsset->maxWalkSpeed)
	{
		//isSprinting = false;
		MaxSpeed = dataAsset->maxWalkSpeed;
		return;
	}
}

void UPlayerPawnMovementComponent::UpdateCrouchSlide(float _deltatime)
{
	if (!playerPawn)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	float _curentSpeed = Velocity.Length();

	if (useCrouchOrSlide)
		inSlide = _curentSpeed > dataAsset->maxWalkSpeed;
	else
		inSlide = false;
	if (inSlide)
		UpdateSlideInSlope();

	FVector _currentSizeVector = playerPawn->GetBodyCollision()->GetUnscaledBoxExtent();
	float _currentSize = _currentSizeVector.Z;

	if (useCrouchOrSlide && !crouchOrSlide && !getUp)
	{
		getUp = CanGetUP() && initialCapsulHalfHeight != _currentSize;
		useCrouchOrSlide = !getUp;
		if (!getUp)
			return;
	}
	else if (!crouchOrSlide && !getUp)
		return;

	float _targetSize = (crouchOrSlide && !getUp) ? dataAsset->crouchCapsuleHalfHeight : initialCapsulHalfHeight;
	
	if (inTransition)
	{
		LOG("Changer");
		inTransition = false;
		playerPawn->GetBodyCollision()->SetBoxExtent(FVector(_currentSizeVector.X, _currentSizeVector.Y, _targetSize),true);
		playerPawn->GetBodyCollision()->RecreatePhysicsState();
	}
}

void UPlayerPawnMovementComponent::UpdateSlideInSlope()
{
	if (!useCrouchOrSlide || !inSlide)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	FHitResult _result;

	bool _onGround = LineTrace(_result, GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, -150.0f), dataAsset->objectCanGetUpLayer);

	FVector _normal = _result.Normal;

	FVector _pos;
	FVector _fwd;
	bool _hit = false;
	FVector _direction = GetGroundPositionAndPositionForward(_hit, playerPawn->GetActorLocation(), playerPawn->GetActorLocation() + playerPawn->GetActorForwardVector() * 100.0f, _pos, _fwd);
	_normal = FVector::CrossProduct(_direction, playerPawn->GetActorRightVector());
	_normal.Normalize();

	if (!_onGround)return;
	float _outSlopPitch;
	float _outSlopRoll;
	UKismetMathLibrary::GetSlopeDegreeAngles(FVector::RightVector, _normal, FVector::UpVector, _outSlopPitch, _outSlopRoll);
	float _slopeDegre = FMath::Abs(_outSlopPitch + _outSlopRoll);
	_slopeDegre = _pos.Z > _fwd.Z ? -_slopeDegre : _slopeDegre;

	FRAME_LOG_CUSTOM("Current Slope Degere : " + FString::SanitizeFloat(_slopeDegre), Yellow);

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
	FVector _floorInfluence = CalculeFloorInfluence(_result.Normal);
	_floorInfluence *= FVector(25.0f, 25.0f, 100.0f); // strat Z ia at 250000.0f

	if (_slopeDegre < 0.0f)
	{
		const FRotator& _rotation = playerPawn->GetActorRotation();
		const FVector& _rightVector = UKismetMathLibrary::GetRightVector(_rotation);
		_floorInfluence += FVector(playerPawn->GetActorRightVector() * movementInput.Y * dataAsset->speedSlideMovement);
	}


	// If the slope is too steep, the influence of the ground is too strong and propels me too violently.
	// If we put FVector(0.0f) in LaunchCharacter, the character stops, and if we remove LaunchCharacter,
	// the character continues to slide, but not according to the slope.
	if (!playerPawn)return;
	if (Velocity.Length() < dataAsset->maxSlideSpeed && (_slopeDegre < 25.0f && _slopeDegre != 0.0f))
		playerPawn->LaunchCharacterCustom(_floorInfluence, false, false); // TODO Maybe Breake with the custome Launch
	else if (Velocity.Length() > dataAsset->maxSlideSpeed)
	{
		FVector _tempSpeed = Velocity;
		_tempSpeed.Normalize();
		Velocity = _tempSpeed * dataAsset->maxSlideSpeed;
	}
	playerPawn->SetStateOfBaihu(EBP_SLIDE);
	//FRotator _newRot = UKismetMathLibrary::FindLookAtRotation(GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + (charMoveComp->Velocity * 2.0f));
	//GetOwner()->SetActorRotation(_newRot + FRotator(_outSlopPitch,0.0f, _outSlopRoll));

	UKismetMathLibrary::GetSlopeDegreeAngles(playerPawn->GetActorRightVector(), _result.Normal, playerPawn->GetActorUpVector(), _outSlopPitch, _outSlopRoll);
	FRotator _newRot = UKismetMathLibrary::FindLookAtRotation(GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + (Velocity * 2.0f));
	//_newRot = FMath::RInterpConstantTo(character->GetActorRotation(), FRotator(_outSlopPitch, _newRot.Yaw, 0.0f), DELTATIME, 100.0f);
	playerPawn->SetActorRotation(FRotator(_outSlopPitch, _newRot.Yaw, 0.0f));
}

void UPlayerPawnMovementComponent::UpdateLastVelocity()
{
	if (!playerPawn)return;
	if (playerPawn->GetDashComponent() && playerPawn->GetDashComponent()->GetInDash()) return;
	if (playerPawn->GetStompComponent() && playerPawn->GetStompComponent()->GetInStomp()) return;
	lastVelocity = Velocity;
}

/*void UPlayerPawnMovementComponent::UpdateTreeGravity()
{
	if (!character || !tree)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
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

	_newGravityDirection = FMath::VInterpTo(GetGravityDirection(), _newGravityDirection, DELTATIME, 10.0f);
	SetGravityDirection(_newGravityDirection);
}*/

void UPlayerPawnMovementComponent::UpdateJump()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (pressedJump && jumpKeyHoldTime < dataAsset->jumpMaxHoldTime)
	{
		jumpKeyHoldTime += DELTATIME;
		playerPawn->LaunchCharacterCustom(FVector(0.0f, 0.0f, dataAsset->jumpZVelocity*2.0f), false, true);
	}

	if (!playerPawn || JumpHelpToCloseToGround())
	{
		useJumpHelp = false;
		return;
	}
	if (useJumpHelp)return;
	JumpHelp();
}

void UPlayerPawnMovementComponent::UpdateOrientToMovement()
{
	if (!playerPawn || !orienteToMovement)return;

	//MovementInput
	if (movementInput.Length() <= 0.0f) return;
	FRAME_LOG("orienteToMovement");
	FVector _direction = FVector(movementInput.X, movementInput.Y, 0.0f);
	FRotator _newRot = UKML::MakeRotFromX(_direction);
	FRotator _playerRot = playerPawn->GetActorRotation();
	_newRot += playerPawn->GetController()->GetControlRotation();
	_newRot = FRotator(_playerRot.Pitch, _newRot.Yaw, _playerRot.Roll);
	_newRot = FMath::RInterpConstantTo(_playerRot, _newRot, DELTATIME, orienteToMovementSpeed);
	playerPawn->SetActorRotation(FRotator(_playerRot.Pitch, _newRot.Yaw, _playerRot.Roll));
}

void UPlayerPawnMovementComponent::UpdateRotationToTheGround()
{
	if (!dataAsset) return;
	if (useTreeGravity)return;

	FHitResult _result;
	bool _hit = UKSL::LineTraceSingle(WORLD, GetActorLocation(), GetActorLocation() - FVector(0.0f, 0.0f, 100.0f), UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (!_hit)
	{
		EndRotationtoTheGround();
		return;
	}

	FHitResult _resultForward;
	FVector _fwd = playerPawn->GetActorForwardVector() * 80.0f;
	_hit = UKSL::LineTraceSingle(WORLD, GetActorLocation() + _fwd, GetActorLocation() - FVector(0.0f, 0.0f, 100.0f) + _fwd, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, {}, EDrawDebugTrace::ForOneFrame, _resultForward, true);
	if (!_hit) return;

	float _slopeDegre = GetSlopeAngle(_result.ImpactNormal);
	_slopeDegre = _result.ImpactPoint.Z > _resultForward.ImpactPoint.Z ? -_slopeDegre : _slopeDegre;
	//FRAME_LOG("SlopeDegre = " + FString::SanitizeFloat(_slopeDegre));
	if (_slopeDegre > walkableFloorAngle || _slopeDegre < -walkableFloorAngle) return;


	FVector _slopedirection = _resultForward.ImpactPoint - _result.ImpactPoint;
	_slopedirection.Normalize();
	FRotator _newRot = UKML::FindLookAtRotation(GetActorLocation(), GetActorLocation() + _slopedirection);
	_newRot = FMath::RInterpTo(playerPawn->GetActorRotation(), _newRot, DELTATIME, 500.0f);
	playerPawn->SetActorRotation(_newRot);
	//LOG("UpdateRotation" + _newRot.ToString());
}

#pragma endregion

//======Public======

//BaseMovement
void UPlayerPawnMovementComponent::Movement(const FInputActionValue& _value)
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	movementInput = _value.Get < FVector2D>();
	if (!canMove || inSlide || !playerPawn || useBrake)return;
	if (isSprinting && !dataAsset->canMoveLeftRight)
	{
		movementInput = FVector2D(movementInput.X, movementInput.Y);
	}


	const FRotator& _rotation = !inAgility ? playerPawn->GetControlRotation() : playerPawn->GetActorForwardVector().Rotation();
	FVector _rightVector = UKismetMathLibrary::GetRightVector(_rotation);
	FVector _forwardVector = UKismetMathLibrary::GetForwardVector(_rotation);
	/*if (useTreeGravity)
	{
		if (GetGravityDirection().Dot(DefaultGravityDirection) < 0.9f)
			_forwardVector = FVector::UpVector;
	}*/
	FVector _move = (_forwardVector * movementInput.X + _rightVector * movementInput.Y) * speed; // TODO Remove Speed
	_move = FVector(_move.X, _move.Y, 0.0f);
	//if (inAgility)
	//{

	//	character->AddMovementInput(FVector(1,0,0));
	//	return;
	//}
	playerPawn->AddMovementInput(_move);
}

void UPlayerPawnMovementComponent::MovementCompleted()
{
	movementInput = FVector2D(0.0f);
}

void UPlayerPawnMovementComponent::Jumping()
{
	if (!canJump || !playerPawn || !playerPawn->CanJump())return;
	/*if (pawn->CanJump())
	{
		onJump.Broadcast();
	}*/
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	if (useCrouchOrSlide && Velocity.Length() <= 0.0f && playerPawn->CanJump())
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(timerPropulsion))
			return;
		canMove = false;
		inPropulse = true;
		TObjectPtr<UBoxComponent> _body = playerPawn->GetBodyCollision();
		if (_body)
		{
			_body->SetEnableGravity(false);
		}
		propulsionStartForward = playerPawn->GetActorForwardVector();//+ FVector(0.0f, 0.0f, 55.0f);
		propulsionOnAirStart = playerPawn->GetActorLocation();//+ FVector(0.0f,0.0f, 55.0f);
		playerPawn->SetStateOfBaihu(EBP_PROPULSION);
		TIMER_LOOP(GetWorld(), timerPropulsion, Propulsion(), DELTATIME, DELTATIME);
		return;
	}

	/*if (useTreeGravity)
	{
		useTreeGravity = false;
		//charMoveComp->SetGravityDirection(charMoveComp->DefaultGravityDirection);
	}*/
	pressedJump = true;
	jumpKeyHoldTime = 0.0f;
	//playerPawn->LaunchCharacterCustom(FVector(0.0f, 0.0f, dataAsset->jumpZVelocity));
	playerPawn->LaunchCharacterCustom(FVector(0.0f, 0.0f, dataAsset->jumpZVelocity), false, true);
}

void UPlayerPawnMovementComponent::StopJumping()
{
	pressedJump = false;
}

void UPlayerPawnMovementComponent::YRotate(const FInputActionValue& _value)
{

	//UKismetSystemLibrary::PrintString(GetWorld(), "Came Input : " + _value.Get<FVector2D>().ToString());
	if (!canRotate)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	//float _xAxis = inverseXAxisCam ? -_value.Get<FVector2D>().X : _value.Get<FVector2D>().X;
	float _yAxis = inverseYAxisCam ? -_value.Get<FVector2D>().Y : _value.Get<FVector2D>().Y;

	//float _X = isSprinting ? _xAxis * dataAsset->antiResistance : _xAxis;
	float _Y = isSprinting ? _yAxis * dataAsset->CamResistance : _yAxis;


	if (!inAgility)
	{
		playerPawn->AddControllerPitchInput(_Y);
	}
	else
	{
		const FRotator& _controllerRotation = playerPawn->GetController()->GetControlRotation();
		const FRotator& _newView = FRotator(_controllerRotation.Pitch - _Y, _controllerRotation.Yaw, _controllerRotation.Roll);
		playerPawn->GetController()->SetControlRotation(_newView);
		//_pawn->AddControllerPitchInput(_Y);
	}
	//else
	//{
	//	USpringArmComponent* springArm = character->GetSpringArm();
	//	springArm->AddRelativeRotation(FRotator(_Y, 0, 0));
	//}
}

void UPlayerPawnMovementComponent::XRotate(const FInputActionValue& _value)
{
	if (!canRotate)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	float _xAxis = inverseXAxisCam ? -_value.Get<FVector2D>().X : _value.Get<FVector2D>().X;
	//float _yAxis = inverseYAxisCam ? -_value.Get<FVector2D>().Y : _value.Get<FVector2D>().Y;

	float _X = isSprinting ? _xAxis * dataAsset->CamResistance : _xAxis;
	//float _Y = isSprinting ? _yAxis * dataAsset->antiResistance : _yAxis;


	if (playerPawn->GetSpringArm()->bUsePawnControlRotation)
	{
		playerPawn->AddControllerYawInput(_X);
	}
	else
	{
		const FRotator& _controllerRotation = playerPawn->GetControlRotation();
		const FRotator& _newView = FRotator(playerPawn->GetControlRotation().Pitch, playerPawn->GetControlRotation().Yaw + _X, playerPawn->GetControlRotation().Roll);
		playerPawn->GetController()->SetControlRotation(_newView);
	}

	//else
	//{
	//	USpringArmComponent* springArm = character->GetSpringArm();
	//	springArm->AddRelativeRotation(FRotator(0, _X, 0));
	//}
//	_pawn->AddControllerPitchInput(_Y);
}

//Sprint
void UPlayerPawnMovementComponent::StartSprint()
{
	if (!playerPawn || isSprinting || useCrouchOrSlide || Velocity.Length() <= 0.0f)return;
	if (!playerPawn->CanJump())return; // to prevent looping sprints in the air
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (Velocity.Length() > dataAsset->maxSprintSpeed - 500.0f)
	{
		LOG("Not StratSprint");
		return;
	}
	isSprinting = true;
	stateRun = false;

	MaxSpeed = dataAsset->maxSprintSpeed;

	FVector _pos;
	FVector _fwd;
	bool _hit;
	FVector _direction = GetGroundPositionAndPositionForward(_hit, playerPawn->GetActorLocation(), playerPawn->GetActorLocation() + playerPawn->GetActorForwardVector() * 100.0f, _pos, _fwd);
	if (!_hit)return;
	_direction.Normalize();
	if (!useTreeGravity)
	{
		LOG("StratSprint");
		playerPawn->LaunchCharacterCustom(playerPawn->GetActorForwardVector() * dataAsset->sprintStartPower, false, false);
	}
		//playerPawn->LaunchCharacterCustom(_direction * dataAsset->sprintStartPower, false, false);
}

void UPlayerPawnMovementComponent::StopSprint()
{
	isSprinting = false;
}

//Crouch/Slide
void UPlayerPawnMovementComponent::Crouching()
{
	if (!useToggleCrouchSlide || !useCrouchOrSlide)
		StartCrouching();
	else if (useToggleCrouchSlide && useCrouchOrSlide)
		StopCrouching();

}

void UPlayerPawnMovementComponent::EndCrouching()
{
	if (useToggleCrouchSlide)return;
	StopCrouching();
}

//Agility
/*void UPlayerPawnMovementComponent::StartAgility(const FInputActionValue& _value)
{
	//if (!character || !canAgility)return;
	//if (Velocity.Length() <= 0.0f || !canAgility) return;// check if in dash
	//if (!dataAsset)
	//{
	//	FRAME_LOG_CUSTOM("Missing DataAsset", Red);
	//	return;
	//}
	//LOG_CUSTOM("Agility", Silver);

	//canAgility = false;
	//rotateSens = dataAsset->agilityAngle * _value.Get <float>();
	//startAgilityRotation = character->GetControlRotation();
	//endAgilityRotation = startAgilityRotation + FRotator(0.0, rotateSens, 0.0f);
	//canAgility = false;
	//TIMER_LOOP(GetWorld(), timerAgility, Agility(), DELTATIME, DELTATIME);

	FRotator _rotationController = pawn->GetControlRotation();
	pawn->SetStateOfBaihu(AGILITY);
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.3f);

	//character->GetSpringArm()->bUsePawnControlRotation = false;
	inAgility = true;
	startDashVelocity = pawn->GetCharacterMovement()->Velocity;
	//FRAME_LOG_CUSTOM("HELLO", White);
	//FRAME_LOG_CUSTOM("HELLO", White);
	//character->
	//character->GetSpringArm()->SetWorldRotation(_rotationController);
}*/

/*void UPlayerPawnMovementComponent::UseAgility()
{

	pawn->SetStateOfBaihu(pawn->GetLastState());
	const FRotator& _springRot = pawn->GetSpringArm()->GetComponentRotation();
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);




	startDashVelocity = pawn->GetSpringArm()->GetForwardVector() * startDashVelocity.Length();

	pawn->GetCharacterMovement()->Velocity = startDashVelocity;
	SetLastVelocity(startDashVelocity);

	//rotateSens = dataAsset->agilityAngle ;
	//startAgilityRotation = character->GetControlRotation();
	//endAgilityRotation = startAgilityRotation + FRotator(0.0, rotateSens, 0.0f);
	//character->Controller->SetControlRotation(_springRot);
	//FRotator _newRot = FMath::RInterpTo(startAgilityRotation, endAgilityRotation, agilityCurrentTimer, 1.0f);
	//float _dot = UKML::GetForwardVector(character->GetControlRotation()).Dot(UKML::GetForwardVector(_newRot));
	//float _rad = FMath::Acos(_dot);
	//float _angleDeg = FMath::RadiansToDegrees(_rad);
	//FVector _newVelocity = Velocity.RotateAngleAxis(_angleDeg, FVector(0.0f));
	//character->GetCharacterMovement()->Velocity = _newVelocity;
	//character->GetSpringArm()->bUsePawnControlRotation = true;
	inAgility = false;

}*/

//Agility
/*void UPlayerPawnMovementComponent::Agility()
{
	if (!pawn)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	//agilityCurrentTimer = FMath::Clamp(agilityCurrentTimer + DELTATIME, 0.0f, 1.0f); // at initiale is 0.05f and not DELTATIME // Maybe DELTATIME /2.0f
	agilityCurrentTimer = FMath::Clamp(agilityCurrentTimer + dataAsset->agilitySpeed / 100.0f, 0.0f, 1.0f);

	if (pawn->GetControlRotation().Equals(endAgilityRotation, 0.9f))
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(timerAgility))
			GetWorld()->GetTimerManager().ClearTimer(timerAgility);
		agilityCurrentTimer = 0.0f;
		canAgility = false;
		TIMER(GetWorld(), timerAgilityCoolDown, EndCoolDownAgility(), dataAsset->agilityCoolDown);

		return;
	}

	FRotator _newRot = FMath::RInterpTo(startAgilityRotation, endAgilityRotation, agilityCurrentTimer, 1.0f);
	pawn->GetController()->SetControlRotation(_newRot);

	float _dot = UKML::GetForwardVector(pawn->GetControlRotation()).Dot(UKML::GetForwardVector(_newRot));
	float _rad = FMath::Acos(_dot);
	float _angleDeg = FMath::RadiansToDegrees(_rad);
	FVector _newVelocity = Velocity.RotateAngleAxis(_angleDeg, FVector(0.0f));
	pawn->GetCharacterMovement()->Velocity = _newVelocity;
}*/

/*void UPlayerPawnMovementComponent::EndCoolDownAgility()
{
	canAgility = true;
	if (GetWorld()->GetTimerManager().IsTimerActive(timerAgilityCoolDown))
		GetWorld()->GetTimerManager().ClearTimer(timerAgilityCoolDown);
}*/

void UPlayerPawnMovementComponent::StartTreeGravity(AActor* _tree)
{
	if (!canTreeGravity)return;
	useTreeGravity = true;
	tree = _tree;
}

void UPlayerPawnMovementComponent::StartBrake()
{
	if (!canBrake)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	useBrake = true;
	LOG_CUSTOM("StartBrake", Red);
	playerPawn->SetStateOfBaihu(EBP_BRAKE);
	Deceleration = dataAsset->brakePower;
}

void UPlayerPawnMovementComponent::EndBrake()
{
	useBrake = false;
}

//======Private======

bool UPlayerPawnMovementComponent::LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug)
{
	bool _hit = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_start,
		_end,
		_layer,
		false,
		TArray<AActor*>(),
		_perssitantDebug ? EDrawDebugTrace::Persistent : EDrawDebugTrace::ForOneFrame,
		_result,
		true);

	return _hit;
}

bool UPlayerPawnMovementComponent::SphereTrace(TArray<FHitResult>& _result, FVector _start, FVector _end, float _radius, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug)
{

	bool _hit = UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(),
		_start,
		_end,
		_radius,
		_layer,
		false,
		TArray<AActor*>(),
		_perssitantDebug ? EDrawDebugTrace::Persistent : EDrawDebugTrace::ForOneFrame,
		_result,
		true);
	return _hit;
}

void UPlayerPawnMovementComponent::JumpHelp()
{
	if (!canJumpHelp || useCrouchOrSlide || !playerPawn || JumpHelpToCloseToGround())return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	FHitResult _result;
	FVector _ledgeStart = playerPawn->GetActorLocation() - FVector(0.0f, 0.0f, dataAsset->offsetZJumpHelp);
	FVector _ledgeEnd = _ledgeStart + (playerPawn->GetActorForwardVector() * dataAsset->sizeDetectionWall);
	bool _hit = LineTrace(_result, _ledgeStart, _ledgeEnd, dataAsset->groundLayer);
	if (!_hit)return;
	JumpCheckWallHeight(_result.GetActor(), _result.ImpactPoint);
}

void UPlayerPawnMovementComponent::JumpCheckWallHeight(TObjectPtr<AActor> _wall, FVector _wallImpactPoint)
{
	if (!playerPawn)return;
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	FVector _min = _wallImpactPoint + FVector(0.0f, 0.0f, dataAsset->recoveryDistanceMin);
	TArray<FHitResult>_result;
	bool _hit = SphereTrace(_result, _min, _min, 1.0f, dataAsset->groundLayer);

	if (_hit)
	{
		FVector _max = _wallImpactPoint + FVector(0.0f, 0.0f, dataAsset->recoveryDistanceMax);
		_hit = SphereTrace(_result, _max, _max, 1.0f, dataAsset->groundLayer);
		useJumpHelp = true;
		if (_hit)return;

		FVector _newLoc = JumpCalculeLedgeLoc(_wall, dataAsset->recoveryDistanceMax, _wallImpactPoint);
		playerPawn->SetActorLocation(FVector(playerPawn->GetActorLocation().X, playerPawn->GetActorLocation().Y, _newLoc.Z));
		Velocity = (playerPawn->GetActorForwardVector() * lastVelocity.Length()) * (1 - dataAsset->looseSpeedFactor);
		return;
	}

	FVector _newLoc = JumpCalculeLedgeLoc(_wall, dataAsset->recoveryDistanceMin, _wallImpactPoint);
	playerPawn->SetActorLocation(FVector(playerPawn->GetActorLocation().X, playerPawn->GetActorLocation().Y, _newLoc.Z));
	useJumpHelp = true;
}

bool UPlayerPawnMovementComponent::JumpHelpToCloseToGround()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return true;
	}

	FHitResult _result;
	FVector _start = playerPawn->GetActorLocation();
	FVector _end = _start - (FVector::UpVector * dataAsset->sizeDetectionGround);
	bool _hit = LineTrace(_result, _start, _end, dataAsset->groundLayer);
	return _hit;
}

FVector UPlayerPawnMovementComponent::JumpCalculeLedgeLoc(TObjectPtr<AActor> _wall, float _height, FVector _wallImpactPoint)
{
	if (!playerPawn)return FVector(0.0f);
	FVector _loc = _wallImpactPoint - playerPawn->GetActorLocation();
	_loc.Normalize();
	_loc.Z = _height;
	_loc *= FVector(90.0f, 90.0f, 1.0f);
	_loc += playerPawn->GetActorLocation();
	return _loc;
}

void UPlayerPawnMovementComponent::EndRotationtoTheGround()
{
	if (!playerPawn)return;
	if (playerPawn->GetActorRotation().Pitch != 0.0f)
	{
		FRotator _newRot = playerPawn->GetActorRotation();
		_newRot.Pitch = 0.0f;
		playerPawn->SetActorRotation(_newRot);
		playerPawn->GetMesh()->SetWorldRotation(_newRot);
	}
}

float UPlayerPawnMovementComponent::GetSlopeAngle(FVector _slopeNormal)
{
	float _outSlopPitch;
	float _outSlopRoll;
	UKismetMathLibrary::GetSlopeDegreeAngles(FVector::RightVector, _slopeNormal, FVector::UpVector, _outSlopPitch, _outSlopRoll);
	float _slopeDegre = FMath::Abs(_outSlopPitch + _outSlopRoll);
	return _slopeDegre;
}

#pragma region Crouch/Slide

void UPlayerPawnMovementComponent::StartCrouching()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	float _curentSpeed = Velocity.Length();
	if ((!canCrouch && _curentSpeed < dataAsset->maxWalkSpeed) || (!canSlide && _curentSpeed > dataAsset->maxWalkSpeed))return;

	useCrouchOrSlide = true;
	crouchOrSlide = true;
	getUp = false;
	inSlide = false;
	inTransition = true;
	MaxSpeed = dataAsset->maxCrouchSpeed;
	Deceleration = dataAsset->slideDeceleration;
	if (playerPawn)
		playerPawn->SetStateOfBaihu(EBP_CROUCH);
	if (Velocity.Length() > dataAsset->maxWalkSpeed)
	{
		TIMER(GetWorld(), timerSlideDuration, StopSliding(), dataAsset->slideDuration);
	}
}

void UPlayerPawnMovementComponent::StopCrouching()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	useCrouchOrSlide = !CanGetUP();
	getUp = CanGetUP();
	crouchOrSlide = false;
	//BrakingDecelerationWalking = dataAsset->walkDecceleration;
	canSlide = false;
	inTransition = true;

	FRotator _newRot = playerPawn->GetActorRotation();
	_newRot.Roll = 0.0f;
	_newRot.Pitch = 0.0f;
	playerPawn->SetActorRotation(_newRot);

	GetWorld()->GetTimerManager().ClearTimer(timerSlideDuration);
	if (Velocity.Length() > dataAsset->maxWalkSpeed)
		TIMER(GetWorld(), timerSlideCoolDown, SetSlideEnable(), dataAsset->slideCoolDown);
}

void UPlayerPawnMovementComponent::StopSliding()
{
	if (inSlide)
	{
		StopCrouching();
		if (playerPawn)
			playerPawn->SetStateOfBaihu(EBP_IDLE);
	}
	else
		GetWorld()->GetTimerManager().ClearTimer(timerSlideDuration);
}

bool UPlayerPawnMovementComponent::CanGetUP()
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return false;
	}
	FHitResult _result;
	bool _cannotGetUp = UKismetSystemLibrary::BoxTraceSingleForObjects(GetWorld(),
		GetOwner()->GetActorLocation(),
		GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, 110.0f),
		dataAsset->boxCanGetUpSize,
		GetOwner()->GetActorRotation(),
		dataAsset->objectCanGetUpLayer,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForOneFrame,
		_result,
		true);
	return !_cannotGetUp;
}

FVector UPlayerPawnMovementComponent::CalculeFloorInfluence(FVector _floorNormal)
{
	if (FVector::UpVector.Equals(FVector(0.0f), 0.0001))return FVector(0.0f);

	FVector _cross1 = FVector::CrossProduct(_floorNormal, FVector::UpVector);
	FVector _cross2 = FVector::CrossProduct(_floorNormal, _cross1);
	_cross2.Normalize(0.0001);
	return _cross2;
}

void UPlayerPawnMovementComponent::SetSlideEnable()
{
	canSlide = true;
	if (playerPawn)
		GetWorld()->GetTimerManager().ClearTimer(timerSlideCoolDown);
}

FVector UPlayerPawnMovementComponent::GetGroundPositionAndPositionForward(bool& _hit, FVector _position, FVector _forward, FVector& _groundOnPosition, FVector& _groundOnForward)
{
	if (!dataAsset)
	{
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
		return FVector::ZeroVector;
	}
	FHitResult _result;
	bool _toutchGround = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_position,
		_position - playerPawn->GetActorUpVector() * 150.0f,
		dataAsset->groundLayer,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForOneFrame,
		_result,
		true);

	if (!_toutchGround)return FVector(0.0f);

	FHitResult _result2;
	bool _toutchGround2 = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
		_forward,
		_forward - playerPawn->GetActorUpVector() * 150.0f,
		dataAsset->groundLayer,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForOneFrame,
		_result2,
		true);

	if (!_toutchGround2)return FVector(0.0f);

	_hit = _toutchGround && _toutchGround2;

	_groundOnPosition = _result.ImpactPoint;
	_groundOnForward = _result2.ImpactPoint;

	return _groundOnForward - _groundOnPosition;
}

#pragma endregion

//Propulsion
void UPlayerPawnMovementComponent::Propulsion()
{
	/*if (!dataAsset)
	{
		LOG_ERROR("Missing DataAsset");
		return;
	}

	curveTime += DELTATIME;
	if (!playerPawn || !dataAsset->curveDistancePropulsion || !dataAsset->curveJumpPropulsion)return;

	float _x = dataAsset->curveDistancePropulsion->GetFloatValue(curveTime) * dataAsset->distancePropulsion * propulsionStartForward.X + propulsionOnAirStart.X;
	float _y = dataAsset->curveDistancePropulsion->GetFloatValue(curveTime) * dataAsset->distancePropulsion * propulsionStartForward.Y + propulsionOnAirStart.Y;
	float _z = dataAsset->curveJumpPropulsion->GetFloatValue(curveTime) * dataAsset->propulsionPower + propulsionOnAirStart.Z;

	playerPawn->SetActorLocation(FVector(_x, _y, _z), true);

	FHitResult _result;
	bool _hit = LineTrace(_result, GetOwner()->GetActorLocation(), GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), dataAsset->objectCanBlockPropulseLayer);

	if (_hit || (curveTime > 1.5f && playerPawn->CanJump()) || zOffset == _z)
	{
		EndPropulsion();
		return;
	}
	zOffset = _z;*/
}

void UPlayerPawnMovementComponent::EndPropulsion()
{
	/*canMove = true;
	inPropulse = false;
	TObjectPtr<UBoxComponent> _body = playerPawn->GetBodyCollision();
	if (_body)
	{
		_body->SetEnableGravity(true);
	}

	curveTime = 0.0f;
	if (GetWorld()->GetTimerManager().IsTimerActive(timerPropulsion))
	{
		playerPawn->SetStateOfBaihu(EStateBaihuPawn::EBP_IDLE);
		GetWorld()->GetTimerManager().ClearTimer(timerPropulsion);
	}*/
}



