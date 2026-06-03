#include "GPE/StalkingHuntSplineManager.h"
#include "GPE/StalkingHint.h"
#include "GPE/StalkedTarget.h"
#include "Components/SplineComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Nodes/BaseNode.h"

AStalkingHuntSplineManager::AStalkingHuntSplineManager()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
    spline = CreateDefaultSubobject<USplineComponent>("Spline");
    spline->SetupAttachment(RootComponent);

}

void AStalkingHuntSplineManager::BeginPlay()
{
    Super::BeginPlay();
    InitializeSystem();
}

/**
 * Called when the target is destroyed.
 * Cleans up all spawned triggers and self-destructs.
 */
void AStalkingHuntSplineManager::OnTargetDestroyed(AActor* _destroyedActor)
{
    for (AStalkingHint* _hint : spawnedHints)
    {
        if (IsValid(_hint))
            _hint->Destroy();
    }

    spawnedHints.Empty();
    Destroy();
}


/**
 * Spawns the reward target and all activation triggers along the spline,
 * aligning each trigger to face the target.
 */
void AStalkingHuntSplineManager::InitializeSystem()
{
    UWorld* _world = GetWorld();
    if (!_world || !stalkingHintClass || !stalkedTargetClass)
        return;

    FVector _targetLocation = spline->GetLocationAtSplinePoint(spline->GetNumberOfSplinePoints() - 1, ESplineCoordinateSpace::World);
    FActorSpawnParameters _spawnParams;
    _spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    target = _world->SpawnActor<AStalkedTarget>(stalkedTargetClass, _targetLocation, FRotator::ZeroRotator, _spawnParams);

    if (target)
    {
        target->OnDestroyed.AddDynamic(this, &AStalkingHuntSplineManager::OnTargetDestroyed);

        if(nodeToTrigger)
            target->SetNodeToTrigger(nodeToTrigger);
    }

    const int _splinePoints = spline->GetNumberOfSplinePoints();
    for (int i = 0; i < _splinePoints - 1; ++i)
    {
        FVector _pointLocation = spline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
        FVector _direction = FVector::ForwardVector;

        // If not the last point, look toward the next one
        if (i < _splinePoints - 1)
        {
            FVector _nextPoint = spline->GetLocationAtSplinePoint(i + 1, ESplineCoordinateSpace::World);
            _direction = (_nextPoint - _pointLocation).GetSafeNormal();
        }
        // If it's the last point, look toward the target (optional fallback)
        else
        {
            _direction = (_targetLocation - _pointLocation).GetSafeNormal();
        }

        FRotator _rotation = _direction.Rotation();

        AStalkingHint* _hint = _world->SpawnActor<AStalkingHint>(stalkingHintClass, _pointLocation, _rotation, _spawnParams);
        if (_hint)
        {
            spawnedHints.Add(_hint);
        }
    }
}