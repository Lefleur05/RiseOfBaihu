// Fill out your copyright notice in the Description page of Project Settings.


#include "IA/ToadDenComponent.h"
#include "SpiritDen.h"
#include <GPE/ToadFlowerManager.h>
#include <Kismet/GameplayStatics.h>
#include <GPE/Nodes/BaseNode.h>


// Sets default values for this component's properties
UToadDenComponent::UToadDenComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UToadDenComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();

	// ...
	
}
void UToadDenComponent::Init()
{
	ownerRef = Cast<ASpiritDen>(GetOwner());
	if (ownerRef)
	{

		ownerRef->GetOnInteractChange().AddDynamic(this, &UToadDenComponent::OnInteract);
		CAST(AToadFlowerManager, _manager, UGameplayStatics::GetActorOfClass(this, AToadFlowerManager::StaticClass()));
		if (ownerRef->GetSpiritIsCapture())
		{
			if (_manager)
			{
			_manager->StartQuest();

			}
		}
		else
		{
			if (_manager)
			{

				_manager->HideAllFlower();
			}
			ownerRef->GetOnSpiritCapture().AddDynamic(this, &UToadDenComponent::OnSpiritCapture);
		}
	}
	// ...
	
}


// Called every frame
void UToadDenComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UToadDenComponent::OnInteract()
{

	CAST(AToadFlowerManager, _manager, UGameplayStatics::GetActorOfClass(this, AToadFlowerManager::StaticClass()));
	if (!_manager)return;

	
	if (_manager->IsFinish() )
	{
		if(nodeToTrigger)
			nodeToTrigger->Trigger();
		ownerRef->GetOnInteractChange().RemoveDynamic(this, &UToadDenComponent::OnInteract);
	}
	else
	{
		if (nodeOnNotFinish)
			nodeOnNotFinish->Trigger();
	}
}
void UToadDenComponent::OnSpiritCapture()
{
	CAST(AToadFlowerManager, _manager, UGameplayStatics::GetActorOfClass(this, AToadFlowerManager::StaticClass()));
	if (!_manager)return;
	_manager->StartQuest();
}
