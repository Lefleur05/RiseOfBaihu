// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/FlyingIslands.h"
#include "GameFramework/Character.h"
#include "GPE/IslandsManager.h"

#include <utility.h>
#include <Kismet/GameplayStatics.h>

// Sets default values
AFlyingIslands::AFlyingIslands()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	body = CreateDefaultSubobject<UStaticMeshComponent>("Body");
	destination = CreateDefaultSubobject<USceneComponent>("Destination");

	body->SetupAttachment(RootComponent);
	destination->SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void AFlyingIslands::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void AFlyingIslands::Init()
{
	destination->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	body->OnComponentHit.AddDynamic(this, &AFlyingIslands::OnHit);
	CAST(AIslandsManager, _manager, UGameplayStatics::GetActorOfClass(this, AIslandsManager::StaticClass()));
	if (_manager)
		_manager->Rebind(this);
}

void AFlyingIslands::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	 CAST(AIslandsManager,_manager,UGameplayStatics::GetActorOfClass(this, AIslandsManager::StaticClass()));
	 if (_manager)
		 _manager->Add(this);
}

// Called every frame
void AFlyingIslands::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (isHit && !GetActorLocation().Equals(destination->GetComponentLocation(), 5))
	{
		MoveToDestination(DeltaTime);
	}
	

}

void AFlyingIslands::OnHit(UPrimitiveComponent* _hitComponent, AActor* _other, UPrimitiveComponent* _otherComponent, FVector _normalImpulse, const FHitResult& _hit)
{

	CAST(ACharacter, _player, _other);
	if (!_player)return;
	
	
	FVector _otherPosition = _player->GetActorLocation();
	FVector _dirOtherToDestination = _otherPosition -destination->GetComponentLocation();
	float _heightDiff = FMath::Abs(FMath::Abs(_otherPosition.Z) - FMath::Abs(body->Bounds.Origin.Z));
	LOG_CUSTOM(FString::SanitizeFloat(_heightDiff), Red);
	
	if (_heightDiff > heightDiff)return;
	_dirOtherToDestination.Z = 0;
	_dirOtherToDestination.Normalize();

	FVector _dirOtherToIsland =   GetActorLocation()- _otherPosition;
	_dirOtherToIsland.Z = 0;
	_dirOtherToIsland.Normalize();

	float _alignement = _dirOtherToDestination.Dot(_dirOtherToIsland);
	float _lookAlignement = _dirOtherToDestination.Dot(_player->GetActorForwardVector());

	
	if (_alignement < -0.3 && _lookAlignement <= 0)
	{
		isHit = true;
		body->OnComponentHit.RemoveDynamic(this, &AFlyingIslands::OnHit);
	}

}

void AFlyingIslands::MoveToDestination(float DeltaTime)
{
	FVector _newLocation = FMath::VInterpConstantTo(GetActorLocation(), destination->GetComponentLocation(), DeltaTime, speed);

	SetActorLocation(_newLocation);
	if (GetActorLocation().Equals(destination->GetComponentLocation(), 5))
	{
		onDestination.Broadcast();
	}
}

void AFlyingIslands::SwapPosition()
{
	FVector _islandPos = GetActorLocation();
	FVector _destination = destination->GetComponentLocation();

	SetActorLocation(_destination);
	destination->SetWorldLocation(_islandPos);
}

void AFlyingIslands::DrawHitValide()
{
	FVector _islandPos = GetActorLocation();
	FVector _dirToDestination = (destination->GetComponentLocation() - _islandPos).GetSafeNormal();

	DrawDebugDirectionalArrow(GetWorld(), _islandPos, _islandPos + _dirToDestination * 1500, 50, FColor::Blue, false, 5, SDPG_Foreground, 10);

	FVector _validHitDir = -_dirToDestination;

	DrawDebugDirectionalArrow(GetWorld(), _islandPos, _islandPos + _validHitDir * 1500, 50, FColor::Green, false, 5, SDPG_Foreground, 10);

	FVector _center = body->Bounds.Origin;
	DrawDebugLine(GetWorld(), _center - FVector(0, 0, heightDiff), _center + FVector(0, 0, heightDiff), FColor::Yellow, false, 5, SDPG_Foreground, 10);
}

void AFlyingIslands::SaveIsFinish()
{
	SetActorLocation(destination->GetComponentLocation());
	isHit = true;
	onDestination.Broadcast();
}

