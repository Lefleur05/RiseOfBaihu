#include "IA/Boss.h"
#include "Utility.h"
#include "SpiritDetectionComponent.h"
#include <Kismet/GameplayStatics.h>
#include <Player/PlayerCharacter.h>
#include <Player/Component/LifeComponent.h>
#include <IA/StaminaComponent.h>

ABoss::ABoss()
{
	PrimaryActorTick.bCanEverTick = true;
	stamina = CreateDefaultSubobject<UStaminaComponent>("Stamina");

	AddOwnedComponent(stamina);
}

void ABoss::BeginPlay()
{
	Super::BeginPlay();
	GetRandomPointOfInterest();
}
void ABoss::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	CLEAR_TIMER(breakTimer);
}

void ABoss::AddNewPointOfInterest()
{
	if (pointsOfInterest.Num() >= 10)
	{
		LOG("TOO MUCH POI, DELETE ONE OR MORE !");
		return;
	}

	if (!actor) return;
	AActor* _actor = GetWorld()->SpawnActor<AActor>(actor, GetActorLocation(), GetActorRotation());
	pointsOfInterest.Add(_actor);
	_actor->AttachToActor(GetSpline(), FAttachmentTransformRules::KeepWorldTransform);
	//_actor->SetActorLabel(FString::FromInt(pointsOfInterest.Num()) + " Point Of Interest"); // => TODO : MAKE THE BUILD CRASH BUT NEEDED IN EDITOR
}

void ABoss::ClearPoints()
{
	int _count = pointsOfInterest.Num();
	TArray<int> _indexToRemove = {};
	for (int _i = 0; _i < _count; _i++)
	{
		if (!IsValid(pointsOfInterest[_i]))
		{
			pointsOfInterest.RemoveAt(_i);
			ClearPoints();
			return;
		}
	}
}

void ABoss::GetRandomPointOfInterest()
{
	int _count = pointsOfInterest.Num();
	if (_count == 0)
	{
		currentPointOfInterest = nullptr;
		return ;
	}
	if (_count == 1)
	{
		if (!currentPointOfInterest)
		{
		currentPointOfInterest = pointsOfInterest[0];
		return ;

		}
		else
		{
			currentPointOfInterest = nullptr;
			GetWorld()->GetTimerManager().SetTimer(getInterestPointTImer, this, &ABoss::GetRandomPointOfInterest, 20, false);
			return ;
		}
	}

	int _rand = FMath::RandRange(0, _count - 1);
	AActor* _last = currentPointOfInterest;
	currentPointOfInterest = pointsOfInterest[_rand];
	if (_last == currentPointOfInterest)
		GetRandomPointOfInterest();

	
}

bool ABoss::CheckIsAtDestination()
{
	if (!currentPointOfInterest)return false;
	
	FVector _destination = currentPointOfInterest->GetActorLocation();
	FVector _location = GetActorLocation();
	if (FVector::Distance(_destination, _location) <= 400.0f&&moveOnSplineComponent->GetState()==ESpiritState::SS_WALK)
	{
		GetRandomPointOfInterest();
		
		return true;
	}
	
	return false;
}

void ABoss::CustomOnContact(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	CAST(APlayerCharacter, _player, OtherActor);

	if (_player)
		OnContact();
}

void ABoss::TakeABreak(bool _break)
{
	moveOnSplineComponent->SetCanMove(!_break);
	takeaBreak = _break;
}

void ABoss::OnContact()
{
	//LOG_CUSTOM("Contact", Red);
	if (!canKnowBack)return;
	//Super::OnContact();
	//LOG("Override");
	APawn* _pawn = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (!_pawn)return;
	APlayerCharacter* _player = Cast<APlayerCharacter>(_pawn);
	if (!_player)return;
	FVector _dir = _player->GetActorLocation() - GetActorLocation();
	 _dir.Normalize();
	 _player->GetMovementComponent()->StopMovementImmediately();
	_player->LaunchCharacter(_dir * knockbackPower, true, true);

	if(canBeHit)
	{
		UpdateHealth();
		onHit.Broadcast();
		if (healthPoint <= 0)
		{
			Super::OnContact();
			
		}

	}
	else
	{
		LOG_CUSTOM("Degat", Red);
		_player->GetLifeComponent()->AddLife(-1);

	}
	canKnowBack = false;
}

void ABoss::UpdateHealth()
{
	if (!canBeHit) return;
	healthPoint--;
	GetDetectionComponent()->SetCanDetect(true); // TODO : remove for a sneak mecanic for the player
	canBeHit = false;
	if (!hurtSound) return;
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), hurtSound, GetActorLocation(), 0.25f, 0.350f, 0.5f);
	//LOG_CUSTOM("Health Down to : " + FString::FromInt(healthPoint), FColor::Red);
}

void ABoss::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!canKnowBack)
	{
		knockbackCurrentTime += DeltaTime;
		canKnowBack = knockbackCurrentTime >= knockbackTime;
		if (canKnowBack)
			knockbackCurrentTime = 0;
	}
	if (CheckIsAtDestination()&&moveOnSplineComponent->GetCanMove()&&!moveOnSplineComponent->GetIsFleeing())
	{
		TakeABreak(true);
		TIMER(GetWorld(), breakTimer, TakeABreak(false), breakTime);
		LOG_CUSTOM("Break", Red);
	}
}
