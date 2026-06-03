// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/ToadFlowerManager.h"
#include "ToadFlower.h"
#include <Kismet/GameplayStatics.h>


// Sets default values
AToadFlowerManager::AToadFlowerManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

}

// Called when the game starts or when spawned
void AToadFlowerManager::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

// Called every frame
void AToadFlowerManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AToadFlowerManager::Init()
{
	for (TSoftObjectPtr<AToadFlower> _softRef : flowers)
	{
		if (_softRef.IsValid())
		{
			AToadFlower* _flower = _softRef.Get();

			_flower->OnCollect().RemoveDynamic(this, &AToadFlowerManager::CheckAllFinish);
			_flower->OnCollect().AddDynamic(this, &AToadFlowerManager::CheckAllFinish);


		}
		else
		{
			AToadFlower* _flower = _softRef.LoadSynchronous();
			if (_flower)
			{
				_flower->OnCollect().RemoveDynamic(this, &AToadFlowerManager::CheckAllFinish);
				_flower->OnCollect().AddDynamic(this, &AToadFlowerManager::CheckAllFinish);

			}

		}
	}

}

void AToadFlowerManager::Add(AToadFlower* _flower)
{
	TSoftObjectPtr< AToadFlower> _flowerSoft = _flower;
	if (!flowers.Contains(_flowerSoft))
		flowers.Add(_flowerSoft);
	
	CheckList();
}
void AToadFlowerManager::StartQuest()
{
	for (TSoftObjectPtr<AToadFlower> _softRef : flowers)
	{
		if (_softRef.IsValid())
		{
			AToadFlower* _flower = _softRef.Get();

			if (_flower && !_flower->isCollected())
			{
				_flower->SetActorEnableCollision(true);
				_flower->SetActorHiddenInGame(false);

			}


		}
		else
		{
			AToadFlower* _flower = _softRef.LoadSynchronous();
			if (_flower)
			{
				if (!_flower->isCollected())
				{
					_flower->SetActorEnableCollision(true);
					_flower->SetActorHiddenInGame(false);

				}

			}

		}
	}
}
void AToadFlowerManager::HideAllFlower()
{
	for (TSoftObjectPtr<AToadFlower> _softRef : flowers)
	{
		if (_softRef.IsValid())
		{
			AToadFlower* _flower = _softRef.Get();

			if (_flower )
			{
				_flower->SetActorEnableCollision(false);
				_flower->SetActorHiddenInGame(true);

			}


		}
		else
		{
			AToadFlower* _flower = _softRef.LoadSynchronous();
			if (_flower)
			{
				
				_flower->SetActorEnableCollision(false);
				_flower->SetActorHiddenInGame(true);

				

			}

		}
	}
}
void AToadFlowerManager::CheckList()
{
	TArray<TSoftObjectPtr<AToadFlower>> _list;

	for (TSoftObjectPtr<AToadFlower> _flower : flowers)
	{
		if (_flower.IsValid())
		{
			_list.Add(_flower);
		}
	}
	flowers = _list;


}
void AToadFlowerManager::SaveAllFinish()
{
	for (TSoftObjectPtr<AToadFlower> _softRef : flowers)
	{
		if (_softRef.IsValid())
		{
			AToadFlower* _flower = _softRef.Get();
			_flower->OnCollect().RemoveDynamic(this, &AToadFlowerManager::CheckAllFinish);

			_flower->GetCollected();


		}
		else
		{
			AToadFlower* _flower = _softRef.LoadSynchronous();
			if (_flower)
			{
				_flower->OnCollect().RemoveDynamic(this, &AToadFlowerManager::CheckAllFinish);

				_flower->GetCollected();

			}
		}
	}
	LOG_CUSTOM("ALLFinish", Black);
	
	isFinish = true;

}
void AToadFlowerManager::CheckAllFinish()
{
	bool _allIsAtDestination = true;
	for (TSoftObjectPtr<AToadFlower> _softRef : flowers)
	{
		if (_softRef.IsValid())
		{
			AToadFlower* _flower = _softRef.Get();
			if (!_flower->isCollected())
				_allIsAtDestination = false;

		}
		else
		{
			AToadFlower* _flower = _softRef.LoadSynchronous();
			if (_flower && !_flower->isCollected())
				_allIsAtDestination = false;
		}
	}
	if (_allIsAtDestination)
	{
		LOG_CUSTOM("ALLFinish", Black);
		
		isFinish = true;

	}
}

void AToadFlowerManager::Rebind(AToadFlower* _flower)
{
	TSoftObjectPtr< AToadFlower> _pathSoft = TSoftObjectPtr<AToadFlower>(_flower);
	if (!flowers.Contains(_pathSoft))
		flowers.Add(_flower);
	_flower->OnCollect().RemoveDynamic(this, &AToadFlowerManager::CheckAllFinish);
	_flower->OnCollect().AddDynamic(this, &AToadFlowerManager::CheckAllFinish);
}

