#include "IA/TrackingEffect.h"
#include "Utility.h"
#include <Runtime/AIModule/Classes/AIController.h>
#include "Spirit.h"
#include "Navigation/PathFollowingComponent.h"
#include <NavigationSystem.h>


ATrackingEffect::ATrackingEffect()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	myMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	movement = CreateDefaultSubobject<UFloatingPawnMovement>("Movement");

	myMesh->SetupAttachment(RootComponent);
	AddOwnedComponent(movement);
}

void ATrackingEffect::BeginPlay()
{
	Super::BeginPlay();
	controllerRef = Cast<AAIController>(GetController());
	if(controllerRef)
		controllerRef->bAllowStrafe = true;

	onFollow.AddDynamic(this, &ATrackingEffect::MoveToSpirit);
	speed = movement->GetMaxSpeed();
	myMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 100.f));
}
void ATrackingEffect::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	CLEAR_TIMER(trackTimer);
}
void ATrackingEffect::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!spiritRef || !playerRef)
	{
		LOG_CUSTOM("Spirit ou Player Non Valide", Red);

		return;
	}
	if(!IsValid(spiritRef))
		Destroy();
	//AdaptToGround();
	/*
	AdaptToGround();*/
	VerifyDistance();
	if (previousLoc == GetActorLocation())
	{
		SetSpiritRef(spiritRef);

	}
	previousLoc = GetActorLocation();
	//MoveToSpirit();

		//DebugLockedPosition();
	/*if(!hasStopMovement)*/
	//controllerRef->MoveToActor(spiritRef);
	//MoveToSpirit();
	//LOG_CUSTOM(spiritRef->GetActorLocation().ToString(), Red);

}

void ATrackingEffect::MoveToSpirit()
{
	//controllerRef->MoveToActor(spiritRef);
	//LOG("Move");
	controllerRef->MoveToLocation(spiritRef->GetActorLocation());
	
	//LOG(FString::FromInt(_result.GetIntValue()));
	/*if(_result == 0)
		controllerRef->MoveToLocation(spiritRef->GetActorLocation());*/
	//if (_result == 0)
		//SetActorLocation(GetActorLocation() + FVector(10, 10, 0));
	

}

void ATrackingEffect::VerifyDistance()
{
	if (!spiritRef) return;
	FVector _loc = GetActorLocation();
	FVector _target = spiritRef->GetActorLocation();
	
	if (FVector::Dist(_target, _loc) <= 500)
		Destroy();

	FVector _playerLoc = playerRef->GetActorLocation();
	float _dist = FVector::Dist(_playerLoc, _loc);
	if (!controllerRef) return;
	if (_dist >= distanceMax)
	{
		
		//controllerRef->StopMovement();
		hasStopMovement = true;
		movement->MaxSpeed = speed * 0.5;
		return;
	}
	else if (hasStopMovement&& _dist < distanceMax)
	{
		//onFollow.Broadcast();
		//SetSpiritRef(spiritRef);
		hasStopMovement = false;
	}
	if (_dist >= distanceMax / 2 && !hasToSlowDown)
	{
		hasToSlowDown = true;
		movement->MaxSpeed = speed * 0.8;

	}
	else if (_dist < distanceMax / 2 && hasToSlowDown)
	{
		hasToSlowDown = false;
		movement->MaxSpeed = speed ;

	}
}

void ATrackingEffect::AdaptToGround()
{
	//LOG("TryAdapt");
	/*FVector _myLoc = GetActorLocation();
	FVector _start = _myLoc + FVector(0,0,100);
	FVector _end = _start + FVector(0, 0, -500);
	FHitResult _result = FHitResult();
	bool _hit = UKSL::LineTraceSingleForObjects(this, _myLoc, _end, groundLayer, false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (_hit && (FMath::Abs(FMath::Abs(_myLoc.Z) - FMath::Abs(_result.ImpactPoint.Z)) <= 50))
	{		
		LOG("MyLoc : " + FString::SanitizeFloat(_myLoc.Z) + " - ImpactLoc : " + FString::SanitizeFloat(_result.ImpactPoint.Z));
		FVector _newLoc = FVector(_myLoc.X, _myLoc.Y, _result.ImpactPoint.Z + 75);
		SetActorLocation(_newLoc);
	}*/
	FVector _myLoc = GetActorLocation() + FVector(0, 0, 100);
	FVector _end = _myLoc + FVector(0, 0, -100);
	FHitResult _result = FHitResult();
	bool _hit = UKSL::LineTraceSingleForObjects(this, _myLoc, _end, groundLayer, false, {}, EDrawDebugTrace::ForOneFrame, _result, true);
	if (_hit /*&& (FMath::Abs(FMath::Abs(_myLoc.Z) - FMath::Abs(_result.ImpactPoint.Z)) <= 50)*/)
	{
		//LOG("MyLoc : " + FString::SanitizeFloat(_myLoc.Z) + " - ImpactLoc : " + FString::SanitizeFloat(_result.ImpactPoint.Z));
		FVector _newLoc = FVector(_myLoc.X, _myLoc.Y, _result.ImpactPoint.Z + 50.0f);
		SetActorLocation(_newLoc);
	}
}



void ATrackingEffect::DebugLockedPosition()
{
	if (hasStopMovement) return;

	FVector _currentLoc = GetActorLocation();
	if (_currentLoc != previousLoc)
	{
		previousLoc = _currentLoc;
		return;
	}
	else
	{
		//LOG("Stuck");
		SetActorLocation(GetActorLocation() + (GetActorForwardVector() * -25.0f));
		controllerRef->MoveToActor(spiritRef);
	}
}

void ATrackingEffect::SetSpiritRef(ASpirit* _spirit)
{
	spiritRef = _spirit;
	/*onFollow.Broadcast();*/
	FAIMoveRequest _req;
	_req.SetGoalActor(spiritRef);
	_req.SetAcceptanceRadius(50.f);
	_req.SetAllowPartialPath(true);
	EPathFollowingRequestResult::Type _result =controllerRef->MoveTo(_req);
	//TIMER_LOOP(this, trackTimer, SetSpiritRef(spiritRef), 3.0f,3.0f);
}
