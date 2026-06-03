// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/BaihuAnimInstance.h"
#include<Player/PlayerCharacter.h>
#include<Player/Component/LifeComponent.h>
#include<Player/Component/DashComponent.h>
#include<Component/PlayerMovementComponent.h>
#include<Player/Component/PropulsionComponent.h>
#include<Utility.h>
#include<Kismet/KismetArrayLibrary.h>
#include <Player/Component/StompComponent.h>

UBaihuAnimInstance::UBaihuAnimInstance()
{
}

void UBaihuAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	InitOwnerAndComponents();

	if (movement)
	{
		movement->GetOnJump().AddDynamic(this, &UBaihuAnimInstance::OnJump);
		movement->OnSprint().AddDynamic(this, &UBaihuAnimInstance::OnSprint);
		movement->OnStartCrouch().AddDynamic(this, &UBaihuAnimInstance::OnStartCrouch);
		movement->OnEndCrouch().AddDynamic(this, &UBaihuAnimInstance::OnEndCrouch);
	}
	if (life)
	{
		life->GetOnHit().AddDynamic(this, &UBaihuAnimInstance::OnHit);
		life->GetOnHealing().AddDynamic(this, &UBaihuAnimInstance::OnHealing);

		life->GetOnDead().AddDynamic(this, &UBaihuAnimInstance::OnDeath);
		life->GetOnRespawn().AddDynamic(this, &UBaihuAnimInstance::OnRespawn);
	}
	if (propulsion)
	{
		propulsion->GetOnPropulse().AddDynamic(this, &UBaihuAnimInstance::OnPropulse);
	}
}

void UBaihuAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super:: NativeUpdateAnimation(DeltaSeconds);
	if (movement)
		UpdateMovementValue(DeltaSeconds);
	if (dash)
		UpdateDashValue();
	if (stomp)
		UpdateStomp();
	
		UpdateIdle(DeltaSeconds);
		
}

void UBaihuAnimInstance::InitOwnerAndComponents()
{
	player = Cast<APlayerCharacter>(GetOwningActor());

	if (player)
	{
		dash = player->GetDashComponent();
		life = player->GetLifeComponent();
		movement = player->GetPlayerMovement();
		propulsion = player->GetPropulsionComponent();
		stomp = player->GetStompComponent();
	}
}

void UBaihuAnimInstance::UpdateMovementValue(float DeltaSeconds)
{
	FVector _velocity = movement->Velocity;
	speed = _velocity.Length();
	onFly = movement->IsFalling();
	inSlide = movement->GetInSlide();
	isUseBrake = movement->GetUseBrake();

	if (onFly)
	{
		if (_velocity.Z < 0)
		{
			freeFallCurrentTime += DeltaSeconds;
			if (freeFallCurrentTime > freeFallTime)
			{
				isFreeFall = true;
			}
		}
	}
	else
	{
		isFreeFall = false;
		freeFallCurrentTime = 0;
	}
}

void UBaihuAnimInstance::UpdateIdle(float DeltaSeconds)
{
	if (!isIdle)
	{
		idleTimer = 0;
		return;
	}
	idleTimer += DeltaSeconds;
	if (idleTimer > idleRandomDelay)
	{
		canPlayIdle = true;
		idleTimer = 0;
		idleRandomDelay=UKismetMathLibrary::RandomFloatInRange(8.0f, 12.0f);
		
		if (!idleList.IsEmpty())
		{
		int32 _index = FMath::RandRange(0, idleList.Num() - 1);
		idleToPlay = idleList[_index];

		}
	}
}

void UBaihuAnimInstance::UpdateDashValue()
{
	inDash = dash->GetInDash();
}
void UBaihuAnimInstance::UpdateStomp()
{
	inStomp = stomp->GetInStomp();
}

void UBaihuAnimInstance::OnJump()
{
	isJumping = true;
}
void UBaihuAnimInstance::OnSprint()
{
	isSprinting = true;
	FTimerHandle _sprintTimer;
	GetWorld()->GetTimerManager().SetTimer(_sprintTimer, this, &UBaihuAnimInstance::OnEndSprint, 0.5, false);
}

void UBaihuAnimInstance::OnHit()
{
	isHit = true;
}

void UBaihuAnimInstance::OnHealing()
{
	isHealing = true;
}

void UBaihuAnimInstance::OnDeath()
{
	isAlive = false;
}

void UBaihuAnimInstance::OnRespawn()
{
	isAlive = true;
}

void UBaihuAnimInstance::OnEndSprint()
{
	isSprinting = false;
}
void UBaihuAnimInstance::OnStartCrouch()
{
	useCrouchOrSlide = true;
}
void UBaihuAnimInstance::OnEndCrouch()
{
	useCrouchOrSlide = false;
}

void UBaihuAnimInstance::OnPropulse()
{
	isPropulse = true;
}
