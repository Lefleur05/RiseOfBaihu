#include "GPE/GoatMiniGameObstacle.h"
#include "GPE/GoatMiniGame.h"
#include "utility.h"

/// <summary>
/// Constructor
/// </summary>
AGoatMiniGameObstacle::AGoatMiniGameObstacle()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	collisions = CreateDefaultSubobject<USphereComponent>("SphereCollision");

	mesh->SetupAttachment(RootComponent);
	collisions->SetupAttachment(mesh);

	collisions->OnComponentBeginOverlap.AddDynamic(this, &AGoatMiniGameObstacle::ObstacleHit);
}

/// <summary>
/// Tick
/// </summary>
void AGoatMiniGameObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MoveAlongSpline(DeltaTime);
}

/// <summary>
/// Moving the obstacle along the spline progressively, then removing the obstacle if it arrives at the end of the movement
/// </summary>
void AGoatMiniGameObstacle::MoveAlongSpline(const float& _deltatime)
{
	if (!splineReference) return;
	currentTime = _deltatime / duration + currentTime;
	const FVector& _location = splineReference->GetLocationAtTime(currentTime, ESplineCoordinateSpace::World, true);
	SetActorLocation(_location);
	if (currentTime < 1.0f) return;
	RemoveObstacle();
}

/// <summary>
/// Removing obstacle from the game object, and destroying actor
/// </summary>
void AGoatMiniGameObstacle::RemoveObstacle()
{
	if (!goatMiniGameReference) return;
	goatMiniGameReference->RemoveObstacle(this);
	Destroy();
}

/// <summary>
/// Called when the players collide with the obstacle, calling a method in the game object and removing this obstacle
/// </summary>
void AGoatMiniGameObstacle::ObstacleHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!Cast<UBoxComponent>(OtherComp)) return;
	CAST(AGoatMiniGame, _goatMinigameRef, OtherActor);
	if (!_goatMinigameRef) return;
	_goatMinigameRef->Hit();
	RemoveObstacle();
}
