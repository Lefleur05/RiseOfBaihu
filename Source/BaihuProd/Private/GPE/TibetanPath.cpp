// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/TibetanPath.h"
#include <Utility.h>
#include "GPE/TibetanManager.h"
#include <Kismet/GameplayStatics.h>



// Sets default values
ATibetanPath::ATibetanPath()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
}

// Called when the game starts or when spawned
void ATibetanPath::BeginPlay()
{
	Super::BeginPlay();
	Init();
	UpdateCurrent();
	
}

void ATibetanPath::Init()
{
	for (TSoftObjectPtr<ATibetanMill> _softRef : mills)
	{
		if (_softRef.IsValid())
		{
			ATibetanMill* _mill = _softRef.Get();

			_mill->OnActivate().RemoveDynamic(this, &ATibetanPath::OnMillActivate);
			_mill->OnActivate().AddDynamic(this, &ATibetanPath::OnMillActivate);


		}
		else
		{
			ATibetanMill* _mill = _softRef.LoadSynchronous();
			if (_mill)
			{
				_mill->OnActivate().RemoveDynamic(this, &ATibetanPath::OnMillActivate);
				_mill->OnActivate().AddDynamic(this, &ATibetanPath::OnMillActivate);

			}
		}
	}
	CAST(ATibetanManager, _manager, UGameplayStatics::GetActorOfClass(this, ATibetanManager::StaticClass()));
	if (_manager)
		_manager->Rebind(this);
	
}
void ATibetanPath::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	CAST(ATibetanManager, _manager, UGameplayStatics::GetActorOfClass(this, ATibetanManager::StaticClass()));
	if (_manager)
		_manager->Add(this);

	CheckList();
}
void ATibetanPath::Destroyed()
{
	Super::Destroyed();
	CAST(ATibetanManager, _manager, UGameplayStatics::GetActorOfClass(this, ATibetanManager::StaticClass()));
	if (_manager)
		_manager->CheckList();
}
void ATibetanPath::UpdateCurrent()
{
	
	if (currentSoft && currentSoft.IsValid())
	{
		ATibetanMill* _current = currentSoft.Get();
		_current->GetStaticMeshComponent()->SetMaterial(0, _current->GetMatOrign());
		_current->SetCanBeActivate(false);
		USkeletalMeshComponent* _body = _current->GetStaticMeshComponent();
		if (_body)
		{
			if (UAnimInstance* _anim = _body->GetAnimInstance())
			{
				FProperty* _prop = _anim->GetClass()->FindPropertyByName("BoneYaw");

				if (FFloatProperty* _floatProp = CastField<FFloatProperty>(_prop))
				{
					_floatProp->SetPropertyValue_InContainer(_anim, 0);
				}
			}

		}
	}
	if (mills.IsValidIndex(currentIndex))
	{
		ATibetanMill* _current = mills[currentIndex].Get();
		if (!_current)return;
		_current->SetCanBeActivate(true);
		currentSoft = mills[currentIndex];
		if (mat)
		{
			_current->GetStaticMeshComponent()->SetMaterial(0, mat);
			
		}
		USkeletalMeshComponent* _body = _current->GetStaticMeshComponent();
		if (_body)
		{
			if (UAnimInstance* _anim = _body->GetAnimInstance())
			{
				FProperty* _prop = _anim->GetClass()->FindPropertyByName("BoneYaw");

				if (FFloatProperty* _floatProp = CastField<FFloatProperty>(_prop))
				{
					_floatProp->SetPropertyValue_InContainer(_anim, currentSpeedRotation);
				}
			}

		}


	}
	else
	{
		Finish();
	}

	
}
void ATibetanPath::OnMillActivate(ATibetanMill* _mill)
{

	ATibetanMill* _currentmill ;

	if (currentSoft.IsValid())
	{
		_currentmill =currentSoft.Get();
	}
	else
	{
		_currentmill = currentSoft.LoadSynchronous();
	}
	if (_currentmill == _mill)
	{
		currentIndex++;
		validTime = _currentmill->GetValidTime();
		currentTime = 0.0f;
		UpdateCurrent();
		isActivate = true;
	}
}
void ATibetanPath::CreateAMill()
{
	ATibetanMill* _mill = GetWorld()->SpawnActor<ATibetanMill>(toSpawn,GetActorTransform());

	mills.Add(TSoftObjectPtr<ATibetanMill>(_mill));
	CheckList();

}
void ATibetanPath::CheckList()
{
	TArray<TSoftObjectPtr<ATibetanMill>> _list;

	for (TSoftObjectPtr<ATibetanMill> _mill : mills)
	{
		if (_mill.IsValid())
		{
			_list.Add(_mill);
		}
	}
	mills = _list;
}
void ATibetanPath::Finish()
{
	for (TSoftObjectPtr<ATibetanMill> _millsoft :mills)
	{
		ATibetanMill* _mill = _millsoft.Get();
		_mill->SetCanBeActivate(false);
		GetWorld()->GetTimerManager().PauseTimer(_mill->GetTimer());
	}
	isActivate = false;
	isFinish = true;
	LOG_CUSTOM("Finie", Blue);
	onFinish.Broadcast();

}
// Called every frame
void ATibetanPath::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(isActivate&&!isFinish)
		CheckTimer(DeltaTime);
}
void ATibetanPath::CheckTimer(float DeltaTime)
{
	currentTime += DeltaTime;
	if (currentTime > validTime)
	{
		
		Reset();
	}
}
void ATibetanPath::Reset()
{
	isActivate = false;
	currentTime = 0.0f;
	currentIndex = 0.0f;
	UpdateCurrent();
}


