// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/TibetanManager.h"
#include<Utility.h>

// Sets default values
ATibetanManager::ATibetanManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ATibetanManager::BeginPlay()
{
	Super::BeginPlay();
	Init();
}
void ATibetanManager::Init()
{
	for (TSoftObjectPtr<ATibetanPath> _softRef : paths)
	{
		if (_softRef.IsValid())
		{
			ATibetanPath* _path = _softRef.Get();

			_path->OnFinish().RemoveDynamic(this, &ATibetanManager::CheckAllFinish);
			_path->OnFinish().AddDynamic(this, &ATibetanManager::CheckAllFinish);


		}
		else
		{
			ATibetanPath* _path = _softRef.LoadSynchronous();
			if (_path)
			{
				_path->OnFinish().RemoveDynamic(this, &ATibetanManager::CheckAllFinish);
				_path->OnFinish().AddDynamic(this, &ATibetanManager::CheckAllFinish);

			}

		}
	}
	
}

void ATibetanManager::Add(ATibetanPath* _path)
{
	TSoftObjectPtr< ATibetanPath> _pathSoft = TSoftObjectPtr<ATibetanPath>(_path);
	if(!paths.Contains(_pathSoft))
		paths.Add(_pathSoft);

	CheckList();
}
void ATibetanManager::CheckList()
{
	TArray<TSoftObjectPtr<ATibetanPath>> _list;

	for (TSoftObjectPtr<ATibetanPath> _path : paths)
	{
		if (_path.IsValid())
		{
			_list.Add(_path);
		}
	}
	paths = _list;


}
void ATibetanManager::SaveAllFinish()
{
	for (TSoftObjectPtr<ATibetanPath> _softRef : paths)
	{
		if (_softRef.IsValid())
		{
			ATibetanPath* _path = _softRef.Get();
			_path->OnFinish().RemoveDynamic(this, &ATibetanManager::CheckAllFinish);

			_path->Finish();


		}
		else
		{
			ATibetanPath* _path = _softRef.LoadSynchronous();
			if (_path)
			{
				_path->OnFinish().RemoveDynamic(this, &ATibetanManager::CheckAllFinish);

				_path->Finish();

			}
		}
	}
	LOG_CUSTOM("ALLFinish", Black);
	if (nodeToTrigger)
		nodeToTrigger->Trigger();
	allIsFinish = true;
	
}
void ATibetanManager::CheckAllFinish()
{
	bool _allIsAtDestination = true;
	for (TSoftObjectPtr<ATibetanPath> _softRef : paths)
	{
		if (_softRef.IsValid())
		{
			ATibetanPath* _island = _softRef.Get();
			if (!_island->IsFinish())
				_allIsAtDestination = false;

		}
		else
		{
			ATibetanPath* _island = _softRef.LoadSynchronous();
			if (_island && !_island->IsFinish())
				_allIsAtDestination = false;
		}
	}
	if (_allIsAtDestination)
	{
		LOG_CUSTOM("ALLFinish", Black);
		if (nodeToTrigger)
			nodeToTrigger->Trigger();
		allIsFinish = true;
	
	}
}

void ATibetanManager::Rebind(ATibetanPath* _path)
{
	TSoftObjectPtr< ATibetanPath> _pathSoft = TSoftObjectPtr<ATibetanPath>(_path);
	if (!paths.Contains(_pathSoft))
		Add(_path);
	_path->OnFinish().RemoveDynamic(this, &ATibetanManager::CheckAllFinish);
	_path->OnFinish().AddDynamic(this, &ATibetanManager::CheckAllFinish);
}

