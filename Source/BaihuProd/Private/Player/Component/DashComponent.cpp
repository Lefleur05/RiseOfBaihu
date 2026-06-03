#include "Player/Component/DashComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Curves/CurveFloat.h"
#include "Player/PlayerCharacter.h"
#include <Kismet/KismetMathLibrary.h>
#include "Camera/CameraPlayerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CustomPlayerCameraManager.h"
#include "Component/PlayerMovementComponent.h"
#include "Utility.h"
#include "Player/Component/StompComponent.h"
#include "Player/Component/HookComponent.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"


// Sets default values for this component's properties
UDashComponent::UDashComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UDashComponent::BeginPlay()
{
	Super::BeginPlay();

	Init();
}


void UDashComponent::Init() {
	character = Cast<APlayerCharacter>(OWNER);
	if (!character)
		return;
	//charMoveComp = character->GetCharacterMovement();
	//body = character->GetBodyCollision();
	playerMovement = character->GetPlayerMovement();
	hookComponent = character->GetHookComponent();

	if (!hookComponent)return;

	//LOG_CUSTOM("hookComponent Event", Turquoise);

	hookComponent->onPropulsionStart.AddDynamic(this, &UDashComponent::ActivateAndRefillDash);
	hookComponent->onSwingStart.AddDynamic(this, &UDashComponent::DesactivateDash);
	hookComponent->onSwingEnd.AddDynamic(this, &UDashComponent::ActivateAndRefillDash);
}


void UDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
	if(inDash)
		Dash();

	if (!canDash && (playerMovement && playerMovement->IsMovingOnGround()) && (hookComponent && !hookComponent->UsingHook()))
	{
		canDash = true;			
	}
	if (waitGroundForRecoverFX && (playerMovement && playerMovement->IsMovingOnGround()))
	{
		DashRecoverFX();
		waitGroundForRecoverFX = false;
	}
	
}

void UDashComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	CLEAR_TIMER(dash);
	CLEAR_TIMER(dashCoolDown);
}

void UDashComponent::StartDash()
{
	if (!dataAsset) return;
	if (!playerMovement)return;
	if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown)) return;
	
	if (!canDash) return;
	if (playerMovement->GetUseCrouchOrSlide())return;
	if (!character || !dataAsset->dashDistanceOnSpeedCurve) return;

	if (inDash)
	{
		if (currentTimeHold < dataAsset->maxTimeHold)
			currentTimeHold += DELTATIME;
		else if (currentTimeHold > dataAsset->maxTimeHold)
			currentTimeHold = dataAsset->maxTimeHold;
		return;
	}

	TObjectPtr<UStompComponent> _stomp = character->GetStompComponent();

	if (_stomp && _stomp->GetInStomp())return;

	//if (_stomp->GetInStomp()) // The Dash looks weird when it cancels the Stomp.
	//	_stomp->SetInStomp() = true;

	TObjectPtr<UPropulsionComponent> _propulsionComponent = character->GetPropulsionComponent();
	if (_propulsionComponent && _propulsionComponent->GetInPropulse())
	{
		if(_propulsionComponent->GetKeepInertia())
			startDashVelocity = playerMovement->GetLastVelocity();
		else
			startDashVelocity = character->GetActorForwardVector() * 1000;
		_propulsionComponent->EndPropulsion();
	}
	else
		startDashVelocity = playerMovement->Velocity;

	currentDashDistance = dataAsset->dashDistanceOnSpeedCurve->GetFloatValue(playerMovement->Velocity.Length());

	FHitResult _result;
	startLocation = character->GetActorLocation();
	FVector _end = startLocation + (character->GetActorForwardVector() * currentDashDistance);
	if (dataAsset->followMeshVerticalRotation)
		if (TObjectPtr<USkeletalMeshComponent> _mesh = character->GetMesh())
			_end = startLocation + (_mesh->GetForwardVector() * currentDashDistance);

	// when ennemy layer is create, take alllayer un remove ennemy layer and use they ( dataAsset->dashLayer = AllLayer - EnnemyLayer)
	bool _hit = BoxTrace(_result, startLocation, _end, false);
	//bool _hit = GetWorld()->LineTraceSingleByChannel(_result,
	//	startLocation,
	//	_end,
	//	ECC_Visibility);

	if (_hit)
	{
		currentDashTargetLoc = _result.ImpactPoint; // Maybe More Close to player
		isBlocked = true;
	}
	else
	{
		currentDashTargetLoc = _end;
		//LOG_CUSTOM("Dash trajectorie is Clear : " + FString::SanitizeFloat(FVector::Dist(character->GetActorLocation(), currentDashTargetLoc)), Turquoise);
	}
	if (dataAsset->useHoldDash)
		initalDashTargetLoc = currentDashTargetLoc;

	gravityScale = playerMovement->GravityScale;
	playerMovement->GravityScale = 0.0f;



	playerMovement->Velocity = FVector(0.0f);
	inDash = true;

	character->SetStateOfBaihu(EStateBaihu::DASH);
	//DrawDebugSphere(WORLD, currentDashTargetLoc, 10.0f, 12.0f, FColor::Red, false, 360.0f);

	DashFX();

	//TIMER_LOOP(GetWorld(), dash, Dash(), DELTATIME, DELTATIME);
}

void UDashComponent::Dash()
{
	if (!dataAsset) return;
	if (!inDash)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(dash))
			CLEAR_TIMER(dash);
	}
	if (!character || !dataAsset)return;

	if (dataAsset->showDebugDash)
	{
		UKSL::DrawDebugLine(WORLD, startLocation + FVector(0.0f, 0.0f, 50.0f), initalDashTargetLoc + FVector(0.0f, 0.0f, 50.0f), FLinearColor::Green, 10.0f);
		UKSL::DrawDebugLine(WORLD, OWNER_LOCATION, currentDashTargetLoc, FLinearColor::Red, 10.0f);
	}

	FVector _newLoc = FVector(0.0f);
	if (dataAsset->useHoldDash && !isBlocked)
	{
		float _timeHold = (currentTimeHold / dataAsset->maxTimeHold);
		float _holdDistance = FMath::Lerp(0.0f, dataAsset->maxHoldDashDistance, _timeHold);

		FVector _dashDirection = currentDashTargetLoc - startLocation;
		_dashDirection.Normalize();
		FVector _holdTarget = _holdDistance * _dashDirection;
		currentDashTargetLoc = initalDashTargetLoc + _holdTarget;

		FHitResult _result;
		bool _hit = false;//GetWorld()->LineTraceSingleByChannel(_result,OWNER_LOCATION, currentDashTargetLoc, ECC_Visibility);
		if (_hit)
		{
			currentDashTargetLoc = _result.ImpactPoint;
			isBlocked = true;
		}
	}

	if (dataAsset->useDashTime)
	{
		currentDashTime += DELTATIME;
		currentDashTime = currentDashTime > dataAsset->dashTime ? dataAsset->dashTime : currentDashTime;
		float _alpha = currentDashTime / dataAsset->dashTime;
		//LOG_CUSTOM("Dash Alpha : " + FString::SanitizeFloat(_alpha), Turquoise);
		_newLoc = FMath::Lerp(startLocation, currentDashTargetLoc, _alpha);
	}
	else
	{
		_newLoc = FMath::VInterpTo(character->GetActorLocation(), currentDashTargetLoc, DELTATIME, dataAsset->dashSpeed);
	}
	if(playerMovement)
		playerMovement->Velocity = FVector(0.0f);
	character->SetActorLocation(_newLoc);

	if (FVector::Dist(character->GetActorLocation(), currentDashTargetLoc) <= dataAsset->minDistanceForEndDash)
	{
		EndDash();
	}
}

void UDashComponent::EndDash()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		CLEAR_TIMER(dash);
	startDashVelocity = character->GetActorForwardVector() * startDashVelocity.Length();
	if (playerMovement)
	{
		playerMovement->GravityScale = gravityScale;
		playerMovement->Velocity = startDashVelocity;
		playerMovement->SetLastVelocity(startDashVelocity);
	}
	inDash = false;
	isBlocked = false;
	canDash = false;
	currentDashTime = 0.0f;
	character->SetStateOfBaihu(character->GetLastState());
	TIMER(GetWorld(), dashCoolDown, EndDashCoolDown(), dataAsset->dashCoolDownTime);
}

void UDashComponent::EndDashCoolDown()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		GetWorld()->GetTimerManager().ClearTimer(dash);
	inDash = false;
	currentTimeHold = 0.0f;
	if (playerMovement)
	{
		playerMovement->GravityScale = gravityScale;
		if (playerMovement->IsMovingOnGround())
			DashRecoverFX();
		waitGroundForRecoverFX = true;
	}



	//if (playerMovement && !playerMovement->IsMovingOnGround()) // ========================================================
	//{
	//	//LOG_CUSTOM("Not End Dash CoolDown", Turquoise);
	//	if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown))
	//		GetWorld()->GetTimerManager().ClearTimer(dashCoolDown);
	//	TIMER(GetWorld(), dashCoolDown, EndDashCoolDown(), DELTATIME);
	//	return;
	//}
	////LOG_CUSTOM("End Dash CoolDown", Turquoise);
	//canDash = true; // ========================================================
}

void UDashComponent::DesactivateDash()
{
	ResetTimerDash();
	canDash = false;
}

void UDashComponent::ActivateDash()
{
	ResetTimerDash();
	canDash = true;
}

void UDashComponent::ActivateAndRefillDash()
{
	ActivateDash();
	ForceRefillDash();
}

void UDashComponent::ResetTimerDash()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		GetWorld()->GetTimerManager().ClearTimer(dash);
	if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown))
		GetWorld()->GetTimerManager().ClearTimer(dashCoolDown);
	inDash = false;
	if (playerMovement)
		playerMovement->GravityScale = gravityScale;
}

void UDashComponent::ForceRefillDash(const bool& _resetCooldown)
{
	canDash = true;
	/*if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		GetWorld()->GetTimerManager().ClearTimer(dash);
	inDash = false;
	currentTimeHold = 0.0f;
	inCooldown = false;
	if (playerMovement)
		playerMovement->GravityScale = 1.0f;*/
	if (!_resetCooldown) return;
	if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown))
		GetWorld()->GetTimerManager().ClearTimer(dashCoolDown);
	EndDashCoolDown();
}

bool UDashComponent::BoxTrace(FHitResult& _result, FVector _start, FVector _end, bool _perssitantDebug)
{
	if (!dataAsset || !character)
		return false;
	FRotator _orientation = FRotator(character->GetActorRotation());
	//if(dataAsset->followMeshVerticalRotation)
	//	if(TObjectPtr<USkeletalMeshComponent> _mesh = character->GetMesh())
	//		_orientation = _mesh->GetComponentRotation();

	FVector _size = FVector(25.0f);
	/*if (body)
	{
		_orientation = body->GetComponentRotation();
		_size = body->GetScaledBoxExtent();
	}*/
	if (character) // Else if
	{
		_orientation = character->GetActorRotation();
	}

	bool _hit = UKismetSystemLibrary::BoxTraceSingle(GetWorld(),
		_start, _end,
		_size,
		_orientation,
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		{},
		_perssitantDebug ? EDrawDebugTrace::Persistent : EDrawDebugTrace::None,
		_result,true);

	return _hit;
}

void UDashComponent::DashFX()
{
	UNiagaraFunctionLibrary::SpawnSystemAttached(dashFX, character->GetRootComponent(),"Root", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);
}

void UDashComponent::DashRecoverFX()
{
	UNiagaraFunctionLibrary::SpawnSystemAttached(dashRecoverFX, character->GetRootComponent(), "Root", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);

}
