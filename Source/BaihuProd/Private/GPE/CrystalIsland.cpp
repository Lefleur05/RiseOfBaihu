// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/CrystalIsland.h"
#include <Kismet/KismetSystemLibrary.h>
#include <Utility.h>
#include "FlyingIslands.h"

// Sets default values
ACrystalIsland::ACrystalIsland()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	direction = CreateDefaultSubobject<USceneComponent>("Dir");
	body = CreateDefaultSubobject<UStaticMeshComponent>("Body");
	ray = CreateDefaultSubobject<UNiagaraComponent>("Niagara");

	direction->SetupAttachment(RootComponent);
	body->SetupAttachment(RootComponent);
	ray->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void ACrystalIsland::BeginPlay()
{
	Super::BeginPlay();
	Init();

}
void ACrystalIsland::Init()
{
	FVector _dir = direction->GetRelativeLocation() ;
	_dir.Normalize();

	_dir *= range;
	ray->SetVariablePosition(FName("Beam End"), _dir);
	ray->SetVariableLinearColor(FName("Color"), color);
	ray->SetVariableInt(FName("Spawn Count"), intensity);
	TIMER_LOOP(this, timer, CheckObstacles(), 0.0f, 0.5f);

	AActor* _parent = GetAttachParentActor();
	if(_parent)
	{
		CAST(AFlyingIslands, _island, _parent);
		if(_island)
		{ 
			_island->OnDestination().AddDynamic(this, &ACrystalIsland::OnDestination);
		}
	}
}

// Called every frame
void ACrystalIsland::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ACrystalIsland::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	CLEAR_TIMER(timer);

}
void ACrystalIsland::OnDestination()
{
	if (changeColorOnDestination)
	{
		ray->SetVariableLinearColor(FName("Color"), endColor);

	}

}

void ACrystalIsland::CheckObstacles()
{
	FVector _niagaraLoc = ray->GetComponentLocation();
	FVector _dir = direction->GetComponentLocation() - ray->GetComponentLocation();
	_dir.Normalize();

	

	FVector _endLoc = _niagaraLoc + _dir*range;
	FHitResult _hit;
	TArray<AActor*>_actorToIgnore;
	bool _obstacle = UKismetSystemLibrary::LineTraceSingleForObjects(this, _niagaraLoc, _endLoc, layout, false, _actorToIgnore, EDrawDebugTrace::ForOneFrame, _hit, true);
	FVector _direction = direction->GetRelativeLocation();
	_direction.Normalize();
	if (_obstacle)
	{

		float _dist = UKismetMathLibrary::Vector_Distance(_niagaraLoc, _hit.ImpactPoint);
		
		
		
		ray->SetVariablePosition(FName("Beam End"), _direction*_dist);
		DrawDebugSphere(WORLD, _niagaraLoc+_dir, 20, 12, FColor::Magenta);

	}
	else
	{
		DrawDebugSphere(WORLD, _niagaraLoc+_dir,20,12,FColor::Magenta);
		ray->SetVariablePosition(FName("Beam End"), _direction*range);

	}
}

