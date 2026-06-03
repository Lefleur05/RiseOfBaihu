#include "Player/PlayerPawn/Component/PawnDashComponent.h"
#include "EnhancedInputComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Curves/CurveFloat.h"
#include <Kismet/KismetMathLibrary.h>
#include "Camera/CameraPlayerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CustomPlayerCameraManager.h"
#include "Utility.h"
#include "Player/Component/StompComponent.h"
#include "Player/Component/HookComponent.h"
#include "Player/PlayerPawn/PlayerPawn.h"


// Sets default values for this component's properties
UPawnDashComponent::UPawnDashComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UPawnDashComponent::BeginPlay()
{
	Super::BeginPlay();

	Init();
}


void UPawnDashComponent::Init() {
	pawn = Cast<APlayerPawn>(OWNER);
	if (!pawn)
		return;
	playerMovement = pawn->GetPlayerMovement();
	//hookComponent = pawn->GetHookComponent();

	//if (!hookComponent)return;

	LOG_CUSTOM("hookComponent Event", Turquoise);

	//hookComponent->onPropulsionStart.AddDynamic(this, &UPawnDashComponent::ActivateDash);
	//hookComponent->onSwingStart.AddDynamic(this, &UPawnDashComponent::DesactivateDash);
	//hookComponent->onSwingEnd.AddDynamic(this, &UPawnDashComponent::ActivateDash);
}

void UPawnDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
}

void UPawnDashComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	CLEAR_TIMER(dash);
	CLEAR_TIMER(dashCoolDown);
}

void UPawnDashComponent::StartDash()
{

	if (!dataAsset) {
		LOG("Pas de dataAsset");

		return;
	}

	if (inDash)
	{
		if (currentTimeHold < dataAsset->maxTimeHold)
			currentTimeHold += DELTATIME;
		else if (currentTimeHold > dataAsset->maxTimeHold)
			currentTimeHold = dataAsset->maxTimeHold;
		return;
	}
	if (!pawn || !playerMovement || !canDash || inDash || !dataAsset->dashDistanceOnSpeedCurve)return;
	TObjectPtr<UPawnStompComponent> _stomp = pawn->GetStompComponent();
	if (_stomp && _stomp->GetInStomp())return;

	//if (_stomp->GetInStomp()) // The Dash looks weird when it cancels the Stomp.
	//	_stomp->SetInStomp() = true;

	if (playerMovement && playerMovement->GetInPropulse())
		playerMovement->EndPropulsion();

	currentDashDistance = dataAsset->dashDistanceOnSpeedCurve->GetFloatValue(playerMovement->Velocity.Length());

	FHitResult _result;
	startLocation = pawn->GetActorLocation();
	FVector _end = startLocation + (pawn->GetActorForwardVector() * currentDashDistance);

	// when ennemy layer is create, take alllayer un remove ennemy layer and use they ( dataAsset->dashLayer = AllLayer - EnnemyLayer)
	bool _hit = LineTrace(_result, startLocation, _end, dataAsset->dashLayer, false); // Old Version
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

	//pawn->GetBodyCollision()->SetEnableGravity(false);
	playerMovement->SetEnableGravity(false);
	startDashVelocity = playerMovement->Velocity;
	playerMovement->Velocity = FVector(0.0f);
	inDash = true;

	TIMER_LOOP(GetWorld(), dash, Dash(), DELTATIME, DELTATIME);
}

void UPawnDashComponent::Dash()
{
	if (!dataAsset)
		return;

	if (!inDash)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(dash))
			CLEAR_TIMER(dash);
	}
	if (!pawn || !dataAsset)return;


	if (dataAsset->showDebugDash)
	{
		UKSL::DrawDebugLine(WORLD, startLocation + FVector(0.0f, 0.0f, 50.0f), initalDashTargetLoc + FVector(0.0f, 0.0f, 50.0f), FLinearColor::Green, 60.0f);
		UKSL::DrawDebugLine(WORLD, OWNER_LOCATION, currentDashTargetLoc, FLinearColor::Red, 60.0f);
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
		bool _hit = GetWorld()->LineTraceSingleByChannel(_result, OWNER_LOCATION, currentDashTargetLoc, ECC_Visibility);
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
		_newLoc = FMath::VInterpTo(pawn->GetActorLocation(), currentDashTargetLoc, DELTATIME, dataAsset->dashSpeed);
	}

	pawn->SetActorLocation(_newLoc);

	if (FVector::Dist(pawn->GetActorLocation(), currentDashTargetLoc) <= dataAsset->minDistanceForEndDash)
	{
		EndDash();
	}
}

void UPawnDashComponent::EndDash()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		CLEAR_TIMER(dash);
	startDashVelocity = pawn->GetActorForwardVector() * startDashVelocity.Length();
	if (pawn)
	{
		//pawn->GetBodyCollision()->SetEnableGravity(true);
		playerMovement->SetEnableGravity(true);
		playerMovement->Velocity = startDashVelocity;
	}
	inDash = false;
	isBlocked = false;
	canDash = false;
	currentDashTime = 0.0f;
	if (playerMovement)
		playerMovement->SetLastVelocity(startDashVelocity);
	TIMER(GetWorld(), dashCoolDown, EndDashCoolDown(), dataAsset->dashCoolDownTime);
}

void UPawnDashComponent::EndDashCoolDown()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		GetWorld()->GetTimerManager().ClearTimer(dash);
	inDash = false;
	currentTimeHold = 0.0f;
	//if (pawn)
	//	pawn->GetBodyCollision()->SetEnableGravity(true);
	if(playerMovement)
		playerMovement->SetEnableGravity(true);

	if (pawn && !pawn->CanJump())
	{
		//LOG_CUSTOM("Not End Dash CoolDown", Turquoise);
		if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown))
			GetWorld()->GetTimerManager().ClearTimer(dashCoolDown);
		TIMER(GetWorld(), dashCoolDown, EndDashCoolDown(), DELTATIME);
		return;
	}
	//LOG_CUSTOM("End Dash CoolDown", Turquoise);
	canDash = true;
}

void UPawnDashComponent::DesactivateDash()
{
	ResetTimerDash();
	canDash = false;
}

void UPawnDashComponent::ActivateDash()
{
	ResetTimerDash();
	canDash = true;
}

void UPawnDashComponent::ResetTimerDash()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(dash))
		GetWorld()->GetTimerManager().ClearTimer(dash);
	if (GetWorld()->GetTimerManager().IsTimerActive(dashCoolDown))
		GetWorld()->GetTimerManager().ClearTimer(dashCoolDown);
	inDash = false;
	//if (pawn)
	//	pawn->GetBodyCollision()->SetEnableGravity(true);
	if (playerMovement)
		playerMovement->SetEnableGravity(true);

}

bool UPawnDashComponent::LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug)
{
	//bool _hit = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
	//	_start,
	//	_end,
	//	_layer,
	//	false,
	//	TArray<AActor*>(),
	//	_perssitantDebug ? EDrawDebugTrace::Persistent : EDrawDebugTrace::ForOneFrame,
	//	_result,
	//	true);

	//TArray<TEnumAsByte<EObjectTypeQuery>> _objects;
	//_objects.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));

	bool _hit = UKismetSystemLibrary::BoxTraceSingleForObjects(GetWorld(), _start, _end, FVector(50.f), FRotator(0), _layer, false, {}, _perssitantDebug ? EDrawDebugTrace::Persistent : EDrawDebugTrace::ForOneFrame, _result, true);

	return _hit;
	/*bool _onGround = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
	GetOwner()->GetActorLocation(),
	GetOwner()->GetActorLocation() + FVector(0.0f, 0.0f, -150.0f),
	objectCanGetUpLayer,
	false,
	TArray<AActor*>(),
	EDrawDebugTrace::ForOneFrame,
	_result,
	true);*/
}