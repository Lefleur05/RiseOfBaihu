// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/SpiritAnimInstance.h"
#include <IA/Spirit.h>
#include<IA/MoveOnSpline.h>
#include<IA/MaskAttack.h>

USpiritAnimInstance::USpiritAnimInstance()
{
}

void USpiritAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	InitOwnerAndComponents();

	
}

void USpiritAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (movement)
	{
		isFlying = movement->GetIsFleeing();
	}

}

void USpiritAnimInstance::InitOwnerAndComponents()
{
	owner = Cast<ASpirit>(TryGetPawnOwner());
	if (owner)
	{
		movement = owner->GetMoveOnSplineComponent();
		attack = owner->GetAttackComponent();

		if (attack)
		{
			attack->OnAttack().AddDynamic(this, &USpiritAnimInstance::OnAttack);
		}
		owner->GetOnDeath().AddDynamic(this, &USpiritAnimInstance::OnDeath);
	}
}

void USpiritAnimInstance::OnAttack()
{
	isAttack = true;


}
void USpiritAnimInstance::OnDeath()
{
	isDead = true;


}