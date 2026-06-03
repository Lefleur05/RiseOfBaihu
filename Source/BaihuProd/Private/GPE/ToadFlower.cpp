// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/ToadFlower.h"
#include <Utility.h>
#include <Kismet/GameplayStatics.h>
#include "ToadFlowerManager.h"
#include <Player/PlayerCharacter.h>


// Sets default values
AToadFlower::AToadFlower()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	body = CreateDefaultSubobject<UStaticMeshComponent>("Body");

	body->SetupAttachment(RootComponent);
}

void AToadFlower::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	CAST(AToadFlowerManager, _manager, UGameplayStatics::GetActorOfClass(this, AToadFlowerManager::StaticClass()));
	if (_manager)
		_manager->Add(this);


}

// Called when the game starts or when spawned
void AToadFlower::BeginPlay()
{
	Super::BeginPlay();
	if (body)
	{
		body->OnComponentBeginOverlap.AddDynamic(this, &AToadFlower::OnHit);
	}
	CAST(AToadFlowerManager, _manager, UGameplayStatics::GetActorOfClass(this, AToadFlowerManager::StaticClass()));
	if (_manager)
		_manager->Rebind(this);
	
}

void AToadFlower::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	CAST(APlayerCharacter, _player, OtherActor);
	if (!_player ||isCollect)return;

	GetCollected();
	if (sound)
		UGameplayStatics::PlaySoundAtLocation(this, sound, GetActorLocation());

}

void AToadFlower::GetCollected()
{
	isCollect = true;
	onCollect.Broadcast();

	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
}

// Called every frame
void AToadFlower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

