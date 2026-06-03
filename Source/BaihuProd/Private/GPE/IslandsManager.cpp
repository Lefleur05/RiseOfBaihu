// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/IslandsManager.h"
#include <Utility.h>

// Sets default values
AIslandsManager::AIslandsManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

}

// Called when the game starts or when spawned
void AIslandsManager::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void AIslandsManager::Init()
{
	
	for (TSoftObjectPtr<AFlyingIslands> _softRef : islands)
	{
		if (_softRef.IsValid())
		{
			AFlyingIslands* _island = _softRef.Get();
			
			if(_island)
				_island->OnDestination().AddDynamic(this, &AIslandsManager::CheckAllIslands);
				

		}
		else
		{
			AFlyingIslands* _island = _softRef.LoadSynchronous();
			if (_island )
				_island->OnDestination().AddDynamic(this, &AIslandsManager::CheckAllIslands);
		}
	}
	
}

// Called every frame
void AIslandsManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AIslandsManager::Add(AFlyingIslands* _islands)
{
	TSoftObjectPtr<AFlyingIslands>_softRef = _islands;
	if (!islands.Contains(_softRef))
	{
		islands.Add(_softRef);
		
	}
}

void AIslandsManager::CheckAllIslands()
{
	bool _allIsAtDestination = true;
	for (TSoftObjectPtr<AFlyingIslands> _softRef :islands)
	{
		if (_softRef.IsValid())
		{
			AFlyingIslands* _island = _softRef.Get();
			if (!_island->IsHit())
				_allIsAtDestination = false;

		}
		else
		{
			AFlyingIslands* _island = _softRef.LoadSynchronous();
			if(_island&&!_island->IsHit())
				_allIsAtDestination = false;
		}
	}
	if (_allIsAtDestination&&crystal)
	{
		

		crystal->SetActivate(true);
		if (nodeToTrigger)
			nodeToTrigger->Trigger();
	}
}

void AIslandsManager::Rebind(AFlyingIslands* _islands)
{
	TSoftObjectPtr<AFlyingIslands>_softRef = _islands;

	if (!islands.Contains(_softRef))
	{
		Add(_islands);

	}

	_islands->OnDestination().RemoveDynamic(this, &AIslandsManager::CheckAllIslands);
	_islands->OnDestination().AddDynamic(this, &AIslandsManager::CheckAllIslands);

}
void AIslandsManager::CheckList()
{
	TArray<TSoftObjectPtr<AFlyingIslands>> _list;

	for (TSoftObjectPtr<AFlyingIslands> _island : islands)
	{
		if (_island.IsValid())
		{
			_list.Add(_island);
		}
	}
	islands = _list;


}
void AIslandsManager::SaveAllFinish()
{
	for (TSoftObjectPtr<AFlyingIslands> _softRef : islands)
	{
		if (_softRef.IsValid())
		{
			AFlyingIslands* _island = _softRef.Get();
			_island->OnDestination().RemoveDynamic(this, &AIslandsManager::CheckAllIslands);

			_island->SaveIsFinish();


		}
		else
		{
			AFlyingIslands* _island = _softRef.LoadSynchronous();
			if (_island)
			{
				_island->OnDestination().RemoveDynamic(this, &AIslandsManager::CheckAllIslands);

				_island->SaveIsFinish();

			}
		}
	}
	crystal->SetActivate(true);
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

}

