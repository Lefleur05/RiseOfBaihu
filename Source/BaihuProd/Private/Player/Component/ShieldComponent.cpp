#include "Player/Component/ShieldComponent.h"
#include <Utility.h>
#include "Player/PlayerCharacter.h"
#include "IA/ProjectileSpirit.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"

// Sets default values for this component's properties
UShieldComponent::UShieldComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UShieldComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
	// ...
	
}


// Called every frame
void UShieldComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (inShield)
		UpdateShield();
	// ...
}

void UShieldComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CLEAR_TIMER(shieldTimer);
	CLEAR_TIMER(shieldCooldownTimer);
	Super::EndPlay(EndPlayReason);
}

void UShieldComponent::Init()
{
	character = Cast<APlayerCharacter>(GetOwner());
}

void UShieldComponent::StartShield()
{
	if (!canShield || inShield)return;
	LOG("Start Shield");
	inShield = true;
	ShieldFX();
	//TIMER_LOOP(WORLD, shieldTimer, UpdateShield(), 0.0f, 0.0f);
}

void UShieldComponent::ShieldFX()
{
	if (!shieldFX) return;
	LOG("Shield");
	UNiagaraFunctionLibrary::SpawnSystemAttached(shieldFX, character->GetRootComponent(), "Root", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);
}

void UShieldComponent::ImpactShieldFX(FHitResult _result)
{
	ImpactShieldFX(_result.ImpactPoint);
}

void UShieldComponent::ImpactShieldFX(const FVector& _impactPoint)
{
	if (!shieldImpactFX || !character) return;
	LOG("Impacte FX");
	FRotator _newRot = UKismetMathLibrary::FindLookAtRotation(_impactPoint, character->GetActorLocation());
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(WORLD, shieldImpactFX, _impactPoint, _newRot);

}

void UShieldComponent::UpdateShield()
{
	FRAME_LOG("In Shield");
	if (!canShield || !character)return;
	shieldCurrentTime += DELTATIME;
	inShield = true;

	if (shieldCurrentTime >= shieldTimeDuration)
	{
		CLEAR_TIMER(shieldTimer);
		EndShield();
		return;
	}

	TArray<FHitResult> _results;
	bool _hit = UKismetSystemLibrary::SphereTraceMultiForObjects(WORLD, character->GetActorLocation(), character->GetActorLocation(), shieldRadius, shieldLayer, false, TArray<TObjectPtr<AActor>>(), EDrawDebugTrace::ForDuration, _results, true,FLinearColor::Red,FLinearColor::Green, 0.2f);
	if (!_hit)return;

	float _resultsSize = _results.Num();
	for (int _i = 0; _i < _resultsSize; _i++)
	{
		if (TObjectPtr<AProjectileSpirit> _projectil = Cast<AProjectileSpirit>(_results[_i].GetActor()))
		{
			ImpactShieldFX(_results[_i]);
			_projectil->DestroyedByShield();
			onShieldBlock.Broadcast();

			CLEAR_TIMER(shieldTimer);
			EndShield();
			return;
		}
	}
	
}

void UShieldComponent::EndShield()
{
	LOG("End Shield");
	inShield = false;
	canShield = false;
	shieldCurrentTime = 0.0f;
	TIMER(WORLD, shieldCooldownTimer, EndCooldownShield(), shieldTimeCooldown);
}

void UShieldComponent::EndCooldownShield()
{
	LOG("End Cooldown Shield");
	canShield = true;
}

