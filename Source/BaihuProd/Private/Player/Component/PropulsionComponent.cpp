// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Component/PropulsionComponent.h"
#include "Utility.h"
#include "Component/PlayerMovementComponent.h"
#include "Player/PlayerCharacter.h"
#include "Camera/CameraPlayerComponent.h"
#include "Player/Component/HookComponent.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"

// Sets default values for this component's properties
UPropulsionComponent::UPropulsionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}

void UPropulsionComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
	// ...
	
}

void UPropulsionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
	if (inPropulse)
		Propulsion();
	// ...
}

void UPropulsionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	CLEAR_TIMER(timerPropulsion);
	CLEAR_TIMER(propulseDelayTimer);
}

void UPropulsionComponent::Init()
{
	character = Cast<APlayerCharacter>(OWNER);
	if (!character)
		return;
	playerMovement = character->GetPlayerMovement();

}

void UPropulsionComponent::StartPropulse()
{
	if (!dataAsset||(propulseDelayTimer.IsValid() && GetWorld()->GetTimerManager().IsTimerActive(propulseDelayTimer)))return;
	
	if (TObjectPtr< UDashComponent> _dash = character->GetDashComponent())
		if (_dash->GetInDash())
			return;
	LOG("StartPropulsion");
	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent())
		if (_hook->UsingHook())
			return;
	if (!playerMovement)return;
	if (!playerMovement->IsMovingOnGround())return;
	if ((dataAsset->needToBeStopped && playerMovement->Velocity.Length() > 0.0f))return;

	if (GetWorld()->GetTimerManager().IsTimerActive(timerPropulsion))
		return;
	playerMovement->SetCanMove(false);
	onPropulse.Broadcast();
	playerMovement->GravityScale = 0.0f;
	propulsionStartForward = character->GetActorForwardVector();//+ FVector(0.0f, 0.0f, 55.0f);
	propulsionOnAirStart = character->GetActorLocation();//+ FVector(0.0f,0.0f, 55.0f);
	character->SetStateOfBaihu(PROPULSION);

	if (playerMovement->GetDataAsset())
		currentDistance = dataAsset->distancePropulsion / playerMovement->GetDataAsset()->maxSprintSpeed * playerMovement->Velocity.Length();

	FXPropulsion();

	playerMovement->SetLastVelocity(playerMovement->Velocity);
	playerMovement->Velocity = FVector(0.0f);
	//TIMER_LOOP(GetWorld(), timerPropulsion, Propulsion(), DELTATIME, DELTATIME);
	TIMER(this, propulseDelayTimer,inPropulse = true,propulseDelay);
}

void UPropulsionComponent::Propulsion()
{
	if (!dataAsset)return;
	if (!inPropulse)return;

	curveTime += DELTATIME;
	if (!character || !playerMovement || !dataAsset->curveDistancePropulsion || !dataAsset->curveJumpPropulsion || !playerMovement->GetDataAsset())return;

	playerMovement->Velocity = FVector(0.0f);

	float _x = character->GetActorLocation().X;
	float _y = character->GetActorLocation().Y;

	if (dataAsset->rotationCanChangeJump)
	{
		_x = currentDistance * DELTATIME * character->GetActorForwardVector().X + character->GetActorLocation().X;
		_y = currentDistance * DELTATIME * character->GetActorForwardVector().Y + character->GetActorLocation().Y;
	}
	else
	{
		_x = dataAsset->curveDistancePropulsion->GetFloatValue(curveTime) * currentDistance * propulsionStartForward.X + propulsionOnAirStart.X;
		_y = dataAsset->curveDistancePropulsion->GetFloatValue(curveTime) * currentDistance * propulsionStartForward.Y + propulsionOnAirStart.Y;

	}
	float _z = dataAsset->curveJumpPropulsion->GetFloatValue(curveTime) * dataAsset->propulsionPower + propulsionOnAirStart.Z;

	character->SetActorLocation(FVector(_x, _y, _z), true);


	TObjectPtr<USkeletalMeshComponent> _body = character->GetMesh();
	FHitResult _result;
	bool _hit = false;
	if (_body)
	{
		FVector _pos = character->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f);
		_hit = UKismetSystemLibrary::BoxTraceSingle(WORLD,
			_pos,
			_pos,
			dataAsset->boxCheckPropulsion,
			_body->GetComponentRotation(),
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false,
			TArray<AActor*>(),
			EDrawDebugTrace::ForOneFrame,
			_result,
			true);
	}
	else
	{
		_hit = UKismetSystemLibrary::LineTraceSingle(GetWorld(),
			GetOwner()->GetActorLocation(),
			GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f),
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false,
			TArray<AActor*>(),
			EDrawDebugTrace::ForOneFrame,
			_result,
			true);
	}

	if (_hit || (curveTime > 1.5f && character->CanJump()) || zOffset == _z)
	{
		EndPropulsion();
		return;
	}
	zOffset = _z;
}

void UPropulsionComponent::EndPropulsion()
{
	playerMovement->SetCanMove(true);
	inPropulse = false;
	playerMovement->GravityScale = 1.0f;
	playerMovement->Velocity = character->GetActorForwardVector() * currentDistance;
	curveTime = 0.0f;
	if (GetWorld()->GetTimerManager().IsTimerActive(timerPropulsion))
	{
		//character->SetStateOfBaihu(EStateBaihu::IDLE); // DO NOT RESET STATE -> if stomp while propulsion, will not make the stomp anim correctly
		GetWorld()->GetTimerManager().ClearTimer(timerPropulsion);
	}
	if (dataAsset && playerMovement && dataAsset->keepInertia)
	{
		playerMovement->Velocity = character->GetActorForwardVector() * playerMovement->GetLastVelocity().Length();
	}

}

void UPropulsionComponent::MovementPropulsion(const FInputActionValue& _value)
{
	if (!dataAsset)return;
	if (!dataAsset->canRotateInPropulsion || !inPropulse || !character->GetCamera())return;
	FVector2D _movementInput = _value.Get <FVector2D>();

	FVector _actorLoc = character->GetActorLocation();
	FVector _targetLoc = character->GetCamera()->GetForwardVector() * _movementInput.X + character->GetCamera()->GetRightVector() * _movementInput.Y + _actorLoc;
	FRotator _targetRot = UKML::FindLookAtRotation(_actorLoc, _targetLoc);
	FRotator _newRot = UKML::RInterpTo(character->GetActorRotation(), _targetRot, DELTATIME, dataAsset->propulsionRotationSpeed);
	character->SetActorRotation(_newRot);

	//Rotate Q and D
	//character->AddActorLocalRotation(FRotator(0.0f, _movementInput.Y * DELTATIME * propulsionRotationSpeed, 0.0f));
	//character->AddControllerYawInput(_movementInput.Y * DELTATIME * propulsionRotationSpeed / 2.0f);
	//TODO make the camera turn as well
	//LOG("MovementPropulsion");

}

void UPropulsionComponent::FXPropulsion()
{
	if (!propulsionFX)return;
	UNiagaraFunctionLibrary::SpawnSystemAttached(propulsionFX, character->GetRootComponent(), "Root", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);

}
