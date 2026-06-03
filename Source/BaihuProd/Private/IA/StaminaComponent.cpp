// Fill out your copyright notice in the Description page of Project Settings.


#include "IA/StaminaComponent.h"
#include "Boss.h"
#include"SpiritDetectionComponent.h"
#include "ProgressBarWorld.h"
#include <Utility.h>

// Sets default values for this component's properties
UStaminaComponent::UStaminaComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UStaminaComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if(progressBar)
		progressBar->Destroy();
}


// Called when the game starts
void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
	// ...
	
}

void UStaminaComponent::Init()
{
	boss = Cast<ABoss>(GetOwner());

	detection = boss->GetDetectionComponent();
	move = boss->GetMoveOnSplineComponent();

	boss->GetOnHit().AddDynamic(this, &UStaminaComponent::ResetStamina);


	if (!progressBar && progressBarClass)
	{
		FActorSpawnParameters _param = FActorSpawnParameters();
		_param.Owner = boss;
		_param.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		_param.TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;
		progressBar=GetWorld()->SpawnActor<AProgressBarWorld>(progressBarClass, boss->GetActorTransform(),_param);
		progressBar->AttachToActor(boss, FAttachmentTransformRules::KeepRelativeTransform);
		progressBar->SetActorRelativeScale3D(FVector(scaleProgressBar, scaleProgressBar, scaleProgressBar));
		progressBar->SetActorRelativeLocation(FVector(0, 0, 400.f));
	}
	
	currentStamina = staminaMax;
	UpdateProgressBar();
	// ...
	
}


// Called every frame
void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (isKo)
		Recover(DeltaTime);
	else
	{
		if (move&&move->GetIsFleeing())
		{
			WearOut(DeltaTime);
		}
	}
	// ...
}

void UStaminaComponent::ResetStamina()
{
	LOG_CUSTOM("Reset", Red);
	currentStamina = staminaMax;
	SetKo(false);
	UpdateProgressBar();
}

void UStaminaComponent::SetKo(bool _isKo)
{
	isKo = _isKo;

	if (move)
	{
		move->SetCanMove(!_isKo);
	}
	if (detection)
	{
		detection->SetCanDetect(!_isKo);
	}
	if (boss)
	{
		boss->SetCanBeHit(_isKo);
	}
}

void UStaminaComponent::Recover(float DeltaTime)
{
	currentStamina += recoveryValue*DeltaTime;
	currentStamina =FMath::Clamp(currentStamina, 0, staminaMax);

	if (isKo && currentStamina == staminaMax)
	{
		SetKo(false);
	}
	UpdateProgressBar();
}

void UStaminaComponent::WearOut(float DeltaTime)
{
	currentStamina -= spendValue* DeltaTime;
	currentStamina = FMath::Clamp(currentStamina, 0, staminaMax);

	if (!isKo && currentStamina == 0)
	{
		SetKo(true);
	}
	UpdateProgressBar();
}

void UStaminaComponent::UpdateProgressBar()
{
	if(progressBar)
	progressBar->SetPercent(currentStamina / staminaMax);
}

