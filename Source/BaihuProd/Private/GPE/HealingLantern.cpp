#include "GPE/HealingLantern.h"
#include "Player/PlayerCharacter.h"
#include <Utility.h>
#include "Player/Component/LifeComponent.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"

// Sets default values
AHealingLantern::AHealingLantern()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AHealingLantern::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

// Called every frame
void AHealingLantern::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (useFX)
	{
		UpdateHealingFX();
	}
	//else
	//{
	//	if (waitTimeToHeal)
	//	{
	//		currentTimeHealing += DeltaTime;
	//		if (currentTimeHealing >= timeHealing)
	//			waitTimeToHeal = false;
	//	}
	//}
	

	if (showDebugRange)
		DebugRange();
}

void AHealingLantern::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CLEAR_TIMER(healingTimer);
	Super::EndPlay(EndPlayReason);
}


void AHealingLantern::Init()
{
	if(!WORLD || !WORLD->GetFirstPlayerController())
	{
		LOG_ERROR("No player Controller");
		return;
	}
	character = Cast<APlayerCharacter>(WORLD->GetFirstPlayerController()->GetPawn());
	if (!character)
	{
		LOG_ERROR("No player character");
		return;
	}
	//SpawnHealingFX();
	TIMER_LOOP(WORLD, healingTimer, HealPlayer(), 0.0f, 0.2f);
}

bool AHealingLantern::InRange()
{
	if (!character)return false;
	return FVector::Dist(GetActorLocation(), character->GetActorLocation()) <= healRange;
}

void AHealingLantern::HealPlayer()
{
	if (!character || !InRange())return;

	if (TObjectPtr<ULifeComponent> _lifeComponent = character->GetLifeComponent())
	{
		if (_lifeComponent->isFullLife())return;
	}

	if (useFX && !waitFXEnd)
	{
		waitFXEnd = true;
		SpawnHealingFX();
	}
	else if(!useFX)
	{
		Heal();
	}

	
}

void AHealingLantern::Heal()
{
	if (TObjectPtr<ULifeComponent> _lifeComponent = character->GetLifeComponent())
	{
		if (fullHeal)
		{
			//if (waitTimeToHeal)return;
			//waitTimeToHeal = true;
			_lifeComponent->LifeRefill();
		}
		else
		{
			//if (waitTimeToHeal)return;
			//waitTimeToHeal = true;
			_lifeComponent->AddLife(healCountPV);
		}
	}
}

void AHealingLantern::DebugRange()
{
	UKismetSystemLibrary::DrawDebugSphere(WORLD, GetActorLocation(), healRange, 12, FLinearColor::Yellow);
}

void AHealingLantern::SpawnHealingFX()
{
	if (!useFX)return;
	currentFX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(WORLD, healingFX, GetActorLocation(), FRotator(0.0f));
	currentFX->SetVisibility(false);
}

void AHealingLantern::UpdateHealingFX()
{
	if (!useFX)return;
	if (!waitFXEnd)return;
	if (!currentFX || !character)return;
	currentTimeGoToTarget += DELTATIME;
	if (currentTimeGoToTarget >= timeGoToTarget)
	{
		currentTimeGoToTarget = 0.0f;
		waitFXEnd = false;
		currentFX->SetWorldLocation(GetActorLocation());
		Heal();
		currentFX->SetVisibility(false);
		return;
	}
	currentFX->SetVisibility(true);
	currentFX->SetWorldLocation(FMath::Lerp(GetActorLocation(), character->GetActorLocation(), currentTimeGoToTarget / timeGoToTarget));

}

