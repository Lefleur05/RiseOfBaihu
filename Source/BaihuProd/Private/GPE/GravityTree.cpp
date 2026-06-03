// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/GravityTree.h"
#include <Utility.h>
#include "Player/PlayerCharacter.h"


void AGravityTree::SetActivate(bool _activate)
{
	activate = _activate;

	if(activate)
		WORLD->GetTimerManager().UnPauseTimer(timer);
	else
		WORLD->GetTimerManager().PauseTimer(timer);


}

// Sets default values
AGravityTree::AGravityTree()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	body = CreateDefaultSubobject<UStaticMeshComponent>("Body");

	body->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AGravityTree::BeginPlay()
{
	Super::BeginPlay();
	Init();
}
void AGravityTree::Init()
{
	GetWorld()->GetTimerManager().SetTimer(timer, this, &AGravityTree::StartAttract, 0.5, true);
	if (!activate)
		WORLD->GetTimerManager().PauseTimer(timer);

}

// Called every frame
void AGravityTree::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGravityTree::StartAttract()
{
	FHitResult _hit;
	FVector _location = GetActorLocation();
	TArray<AActor*>_actors;

	if (UKismetSystemLibrary::SphereTraceSingleForObjects(this, _location, _location, 10000, layout, false, _actors, EDrawDebugTrace::ForOneFrame, _hit, true))
	{
		CAST(APlayerCharacter, _player, _hit.GetActor());
		if (_player)
		{
			UPlayerMovementComponent* _movement = _player->GetPlayerMovement();
			if (_movement)
			{
				_movement->StartTreeGravity(this);
				WORLD->GetTimerManager().PauseTimer(timer);

			}
		}
	}

}

