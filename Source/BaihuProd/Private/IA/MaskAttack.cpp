#include "IA/MaskAttack.h"
#include "Spirit.h"
#include "IA/SpiritDetectionComponent.h"
#include "IA/ProjectileSpirit.h"
#include "IA/ObstacleSpirit.h"

UMaskAttack::UMaskAttack()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UMaskAttack::InitBind()
{
	if (!projectileRef || !obstacleRef) return; // Might need change if we want to have just one of the two attack

	owner->GetDetectionComponent()->GetOnStartFlee().AddDynamic(this, &UMaskAttack::StartAttackPattern);
	owner->GetMoveOnSplineComponent()->GetOnReturnedWalk().AddDynamic(this, &UMaskAttack::StopAttackPattern);
	owner->GetOnDeath().AddDynamic(this, &UMaskAttack::DestroyAllObstacles);
}

void UMaskAttack::StartAttackPattern(bool _needReverse)
{
	if (!firstAttackHandle.IsValid() && !otherAttackHandle.IsValid())
	{
		TIMER(GetWorld(), firstAttackHandle, ChooseAttack(), firstAttackTimerDelay);
		return;
	}
}

void UMaskAttack::StopAttackPattern()
{
	CLEAR_TIMER(firstAttackHandle);
	CLEAR_TIMER(otherAttackHandle);
}

void UMaskAttack::ChooseAttack()
{
	int _random = FMath::RandRange(0, 1);
	if (_random == 0)
	{
		if(useAnimation)onAttack.Broadcast();
		else
		{
			ShootProjectile();
		}

	}
	else
		SpawnObstacle();

	LaunchRandomAttackTimer();
}

void UMaskAttack::LaunchRandomAttackTimer()
{
	CLEAR_TIMER(otherAttackHandle);

	float _randomDelay = FMath::RandRange(otherAttackTimerMinimum, otherAttackTimerMaximum);
	TIMER(GetWorld(), otherAttackHandle, ChooseAttack(), _randomDelay);
}

void UMaskAttack::BeginPlay()
{
	Super::BeginPlay();

	owner = Cast<ASpirit>(GetOwner());

	if (owner)
	{
		InitBind();
		// TODO DELETE when all animation is done
		USkeletalMeshComponent* _mesh = owner->FindComponentByClass<USkeletalMeshComponent>();

		if (_mesh)
		{
			UAnimInstance* _anim = _mesh->GetAnimInstance();
			if (_anim)
			{
				useAnimation = true;
			}
		}
	}

}

void UMaskAttack::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UMaskAttack::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	StopAttackPattern();
}

void UMaskAttack::SpawnObstacle()
{
	if (!obstacleRef) return;

	AObstacleSpirit* _obstaclesObj = GetWorld()->SpawnActor<AObstacleSpirit>(obstacleRef, owner->GetActorLocation(), owner->GetActorRotation());
	if (_obstaclesObj)
		obstaclesObj.Add(_obstaclesObj);

	if (obstaclesObj.Num() > 3)
	{
		AObstacleSpirit* _obj = obstaclesObj[0];
		obstaclesObj.RemoveAt(0);		
		if(_obj && IsValid(_obj))
			_obj->Destroy();
	}
}

void UMaskAttack::ShootProjectile()
{
	if (!projectileRef) return;
	if (projectileObj) projectileObj->Destroy();

	projectileObj = GetWorld()->SpawnActor<AProjectileSpirit>(projectileRef, owner->GetActorLocation(), FRotator(0));
	if (projectileObj)
	{
		projectileObj->SetTarget(Cast<AActor>(GetWorld()->GetFirstPlayerController()->GetPawn()));
		projectileObj->SetSpeed(projectileSpeed);
	}
}

void UMaskAttack::DestroyAllObstacles()
{
	for (AObstacleSpirit* _obst : obstaclesObj)
	{
		if(IsValid(_obst))
			_obst->Destroy();
	}
	obstaclesObj.Empty();
	CLEAR_TIMER(firstAttackHandle);
	CLEAR_TIMER(otherAttackHandle);
	LOG_CUSTOM("Destroy", Blue);
}
