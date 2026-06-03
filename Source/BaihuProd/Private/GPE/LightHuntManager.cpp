#include "GPE/LightHuntManager.h"
#include "Components/SplineComponent.h"
#include "GPE/Lantern.h"
#include "TimerManager.h"
#include <Kismet/KismetSystemLibrary.h>
#include <Kismet/GameplayStatics.h>

/// <summary>
/// Constructor
/// </summary>
ALightHuntManager::ALightHuntManager()
{
    PrimaryActorTick.bCanEverTick = false;
    spline = CreateDefaultSubobject<USplineComponent>("Spline");
    RootComponent = spline;
}

/// <summary>
/// BeginPlay
/// </summary>
void ALightHuntManager::BeginPlay()
{
	Super::BeginPlay();
    SpawnGPEsAlongSpline();
}

/// <summary>
/// Creates a list of actor along the spline, on each point of the spline, and sets their manager reference to this actor
/// </summary>
void ALightHuntManager::SpawnGPEsAlongSpline()
{
    if (!gpeClass) return;

    int _numPoints = spline->GetNumberOfSplinePoints();
    for (int i = 0; i < _numPoints; ++i)
    {
        FVector _location = spline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
        FRotator _rotation = spline->GetRotationAtSplinePoint(i, ESplineCoordinateSpace::World);

        ALantern* _newLantern = GetWorld()->SpawnActor<ALantern>(gpeClass, _location, _rotation);
        if (_newLantern)
        {
            _newLantern->SetManagerRef(this);
            gpeList.Add(_newLantern);
        }
    }
}

/// <summary>
/// This is called when the timer to activate all lights runs out
/// </summary>
void ALightHuntManager::OnTimerExpired()
{
    ResetAllLanterns();
}

/// <summary>
/// This is called when any light is triggered for the first time, starting some timers
/// </summary>
void ALightHuntManager::OnGPEActivated(ALantern* _lantern)
{
    if (!timerStarted)
    {
        timerStarted = true;
        GetWorldTimerManager().SetTimer(globalTimerHandle, this, &ALightHuntManager::OnTimerExpired, globalTimeLimit, false);
    }

    activeCount++;

    if (activeCount >= gpeList.Num())
    {
        GetWorldTimerManager().ClearTimer(globalTimerHandle);
        Win();
        onCollected.Broadcast();
    }
}

/// <summary>
/// This is called when all the lights of the managers were triggered before the timer runs out
/// </summary>
void ALightHuntManager::Win()
{
    timerStarted = false;

    if (nodeToTrigger)
        nodeToTrigger->Trigger();
}

/// <summary>
/// This is called when the timers runs out, reseting the state of all the lights associated with this manager
/// </summary>
void ALightHuntManager::ResetAllLanterns()
{
    GetWorldTimerManager().ClearTimer(globalTimerHandle);
    activeCount = 0;
    timerStarted = false;

    for (ALantern* _lantern : gpeList)
    {
        if (_lantern)
            _lantern->ResetGPE();
    }
}

void ALightHuntManager::WinFromBP()
{
    Win();
    for (TObjectPtr<ALantern> _lantern : gpeList)
        _lantern->SetGPEActive();
}
