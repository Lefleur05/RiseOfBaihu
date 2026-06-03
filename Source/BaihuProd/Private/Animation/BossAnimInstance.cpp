// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/BossAnimInstance.h"
#include <IA/MoveOnSpline.h>
#include <Kismet/KismetMathLibrary.h>
#include <IA/Boss.h>
#include<Utility.h>
#include "NiagaraComponent.h"

UBossAnimInstance::UBossAnimInstance()
{
}

void UBossAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	bossOwner = Cast<ABoss>(owner);
	InitOwnerAndComponents();
	RandomIdle();
}

void UBossAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (movement)
		UpdateMovement(DeltaSeconds);
	if (bossOwner)
		UpdateBoss();
}
void UBossAnimInstance::InitOwnerAndComponents()
{
	Super::InitOwnerAndComponents();
	if (bossOwner)
	{
		bossOwner->GetOnHit().AddDynamic(this, &UBossAnimInstance::OnHit);
		
	}
	
}

void UBossAnimInstance::UpdateMovement(float DeltaSeconds)
{
	state = movement->GetState();

	if (state == ESpiritState::SS_SLOWDOWN)
	{
		float _timeToSlowDown = movement->TimeToSlowDown();

		slowDownSpeed=UKismetMathLibrary::FInterpTo_Constant(slowDownSpeed,1, DeltaSeconds,1/_timeToSlowDown);
		
	}
	const UEnum* _enumPtr = StaticEnum<ESpiritState>();

}

void UBossAnimInstance::UpdateBoss()
{
	canBeHit = bossOwner->GetCanBeHit();

	takeBreak = bossOwner->GetTakeBreak();
}

void UBossAnimInstance::RandomIdle()
{
	if (!idleList.IsEmpty())
	{
		int32 _index = FMath::RandRange(0, idleList.Num() - 1);
		idleToPlay = idleList[_index];

	}
}
void UBossAnimInstance::OnHit()
{
	onHit = true;
}

void UBossAnimInstance::SetSpinningEffect(bool _activate)
{
	if (!bossOwner)return;

	UNiagaraComponent* _niagara =bossOwner->GetComponentByClass<UNiagaraComponent>();
	if (!_niagara)return;
	if (_activate)
		_niagara->Activate();
	else
		_niagara->Deactivate();



}
