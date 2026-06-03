// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/CrystalsCluster.h"
#include <Kismet/KismetSystemLibrary.h>
#include <Utility.h>
#include "GPE/IslandsManager.h"
#include <Kismet/GameplayStatics.h>




// Sets default values
ACrystalsCluster::ACrystalsCluster()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	body = CreateDefaultSubobject<UStaticMeshComponent>("Body");

	body->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ACrystalsCluster::BeginPlay()
{
	Super::BeginPlay();
	Init();

}
void ACrystalsCluster::SetActivate(bool _activate)
{
	activate = _activate;
	SetActorEnableCollision(activate);
	SetActorHiddenInGame(!activate);

}
void ACrystalsCluster::Init()
{
	SetActorEnableCollision(activate);
	SetActorHiddenInGame(!activate);
	
	

}


void ACrystalsCluster::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	CAST(AIslandsManager, _manager, UGameplayStatics::GetActorOfClass(this, AIslandsManager::StaticClass()));
	if (_manager)
		_manager->SetCrystal(this);
}

// Called every frame
void ACrystalsCluster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}





void ACrystalsCluster::Interact_Implementation()
{
	if (!activate &&!tree/*|| !canBeTrigger*/)return;
	//Active l''arbre
	tree->SetActivate(true);
}

