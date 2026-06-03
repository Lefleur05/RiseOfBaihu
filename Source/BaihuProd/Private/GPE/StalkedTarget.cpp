#include "GPE/StalkedTarget.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"

/// <summary>
/// Constructor
/// </summary>
AStalkedTarget::AStalkedTarget()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(RootComponent);

	collisionSphere = CreateDefaultSubobject<USphereComponent>("CollisionSphere");
	collisionSphere->SetupAttachment(mesh);
	collisionSphere->InitSphereRadius(80.0f);
	collisionSphere->SetCollisionProfileName("OverlapAllDynamic");
}

/// <summary>
/// BeginPlay
/// </summary>
void AStalkedTarget::BeginPlay()
{
	Super::BeginPlay();
	collisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AStalkedTarget::OnOverlapTargetBegin);
}

/// <summary>
/// Calls "RewardStalkingHunt" when the player characters collides with this actor
/// </summary>
void AStalkedTarget::OnOverlapTargetBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACharacter* _player = Cast<ACharacter>(OtherActor);
	if (_player)
	{
		RewardStalkingHunt(_player);
		onCollected.Broadcast();
	}
}

/// <summary>
/// Calls a node if present, then destroy this actor
/// </summary>
void AStalkedTarget::RewardStalkingHunt(ACharacter* _player)
{
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	Destroy();
}


