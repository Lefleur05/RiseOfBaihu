#include "IA/ProjectileSpirit.h"
#include <Kismet/KismetMathLibrary.h>
#include <Player/PlayerCharacter.h>
#include "Player/Component/LifeComponent.h"

AProjectileSpirit::AProjectileSpirit()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	fx = CreateDefaultSubobject<UNiagaraComponent>("FX");

	mesh->SetupAttachment(RootComponent);
	fx->SetupAttachment(RootComponent);
	//AddOwnedComponent(fx);
}

void AProjectileSpirit::SetTarget(AActor* _target)
{
	if (_target)
		target = _target;

	if (target)
	{
		FVector _playerPosition = target->GetActorLocation();
		FVector _myPos = GetActorLocation();

		FRotator _lookAt = UKismetMathLibrary::FindLookAtRotation(_myPos, _playerPosition);
		if (_lookAt != FRotator(0))
			SetActorRotation(_lookAt);
	}
}

void AProjectileSpirit::SetSpeed(float _speed = 500.0f)
{
	speed = _speed;
}


void AProjectileSpirit::BeginPlay()
{
	Super::BeginPlay();
	
	mesh->OnComponentBeginOverlap.AddDynamic(this, &AProjectileSpirit::OnOverlapBegin);	

	SetLifeSpan(lifeSpan);

	if (fx)
		fx->Activate();
}

void AProjectileSpirit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(target)
		MoveToTarget(DeltaTime);
}

void AProjectileSpirit::MoveToTarget(float _delta)
{
	FVector _newPos = GetActorLocation() + (GetActorForwardVector() * speed * _delta);
	SetActorLocation(_newPos);
}

void AProjectileSpirit::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerCharacter* _player = Cast<APlayerCharacter>(OtherActor);
	if (_player)
	{
		//Deal Damage - Slow ?
		_player->GetLifeComponent()->RemoveLife(1);
		Destroy();
	}
}

void AProjectileSpirit::DestroyedByShield()
{
	Destroy();
}