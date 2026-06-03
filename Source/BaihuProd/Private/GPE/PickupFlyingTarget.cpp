#include "GPE/PickupFlyingTarget.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"


APickupFlyingTarget::APickupFlyingTarget()
{
	PrimaryActorTick.bCanEverTick = true;

    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
    mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    mesh->SetupAttachment(RootComponent);

    pickupCollision = CreateDefaultSubobject<USphereComponent>("PickupCollision");
    pickupCollision->SetupAttachment(mesh);
    pickupCollision->InitSphereRadius(40.0f);
    pickupCollision->SetCollisionProfileName("OverlapAllDynamic");

    detectionSphere = CreateDefaultSubobject<USphereComponent>("DetectionSphere");
    detectionSphere->SetupAttachment(RootComponent);
    detectionSphere->InitSphereRadius(400.0f);
    detectionSphere->SetCollisionProfileName("OverlapAllDynamic");

    maxAllowedSpeed = 600.0f;
    maxHoverHeight = 180.0f;
    escapeMoveSpeed = 900.0f;
    minTakeOffHeight = 250.0f;
    maxAdditionalHeight = 500.0f;
    respawnDelay = 1.0f;

    idleHoverAmplitude = 20.0f;
    idleHoverSpeed = 2.0f;

    hoverInterpSpeed = 6.0f;
    descendInterpSpeed = 4.0f;

    isEscaping = false;
    trackedPlayer = nullptr;

    currentHoverOffset = 0.0f;
    targetHoverOffset = 0.0f;
    currentBaseOffsetZ = 0.0f;
    idleTime = 0.0f;

}

void APickupFlyingTarget::BeginPlay()
{
	Super::BeginPlay();

    InitializeSpawnPoints();

    detectionSphere->OnComponentBeginOverlap.AddDynamic(this, &APickupFlyingTarget::OnDetectionBegin);
    detectionSphere->OnComponentEndOverlap.AddDynamic(this, &APickupFlyingTarget::OnDetectionEnd);
    pickupCollision->OnComponentBeginOverlap.AddDynamic(this, &APickupFlyingTarget::OnPickupOverlap);
	
}

void APickupFlyingTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (isEscaping)
    {
        TickEscapeMovement(DeltaTime);
        return;
    }

    if (trackedPlayer)
    {
        TickPlayerTracked(DeltaTime);
    }
    else
    {
        TickIdleHover(DeltaTime);
    }

}

/**
 * Handles the movement of the object when it is escaping (flying away).
 * Moves smoothly toward its escape target and triggers OnEscapeReached() once close enough.
 */
void APickupFlyingTarget::TickEscapeMovement(float DeltaTime)
{
    FVector _current = GetActorLocation();
    FVector _dir = escapeTarget - _current;
    const float _dist = _dir.Size();

    if (_dist <= KINDA_SMALL_NUMBER)//if dist is nearly equal to 0 or a little above (1.e-4f)
    {
        OnEscapeReached();
        return;
    }

    _dir.Normalize();
    FVector _move = _dir * escapeMoveSpeed * DeltaTime;
    if (_move.Size() >= _dist)
        SetActorLocation(escapeTarget);
    else
        SetActorLocation(_current + _move);
}

/**
 * Called when a player is being tracked inside the detection sphere.
 * Adjusts hover height proportionally to the player's speed and triggers escape if over the limit.
 */
void APickupFlyingTarget::TickPlayerTracked(float DeltaTime)
{
    const float _speed = trackedPlayer->GetVelocity().Size();
    const float _ratio = FMath::Clamp(_speed / maxAllowedSpeed, 0.f, 1.f);

    targetHoverOffset = FMath::Lerp(currentBaseOffsetZ, maxHoverHeight, _ratio);

    currentHoverOffset = FMath::FInterpTo(currentHoverOffset, targetHoverOffset, DeltaTime, hoverInterpSpeed);

    idleTime += DeltaTime;
    const float _smallWobble = FMath::Sin(idleTime * idleHoverSpeed * 2 * PI) * (idleHoverAmplitude * 0.3f);

    FVector _newLoc = baseLocation + FVector(0, 0, currentHoverOffset + _smallWobble);
    SetActorLocation(_newLoc);

    if (_speed >= maxAllowedSpeed)
        StartEscape(_speed);
}

/**
 * Handles idle hovering motion when no player is nearby.
 * Smoothly returns to base height and applies a sine-based levitation wobble.
 */
void APickupFlyingTarget::TickIdleHover(float DeltaTime)
{
    idleTime += DeltaTime;

    currentHoverOffset = FMath::FInterpTo(currentHoverOffset, 0.0f, DeltaTime, descendInterpSpeed);

    const float _idleZ = FMath::Sin(idleTime * idleHoverSpeed * 2 * PI) * idleHoverAmplitude;
    FVector _newLoc = baseLocation + FVector(0, 0, _idleZ + currentHoverOffset);
    SetActorLocation(_newLoc);
}

/**
 * Enables or disables visibility and collision for the mesh and pickup collision sphere.
 * Used when hiding the object during escape or respawn phases.
 */
void APickupFlyingTarget::SetActiveCollisionAndVisibility(bool _isActive)
{
    mesh->SetVisibility(_isActive, true);
    mesh->SetCollisionEnabled(_isActive ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    pickupCollision->SetCollisionEnabled(_isActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}

/**
 * Called when the player successfully collects the pickup.
 */
void APickupFlyingTarget::RewardPlayer(ACharacter* _player)
{
    //TODO Give Lore Here!!!!!!!!!!!!!!!!!
    if (nodeToTrigger)
        nodeToTrigger->Trigger();

    Destroy();
}

/**
 * Randomly selects an initial spawn point at BeginPlay.
 * If no spawn points are defined, defaults to world origin (0,0,0).
 */
void APickupFlyingTarget::InitializeSpawnPoints()
{
    /*FVector _chosenStartPos = FVector::ZeroVector;
    if (spawnPoints.Num() > 0)
    {
        _chosenStartPos = spawnPoints[FMath::RandRange(0, spawnPoints.Num() - 1)];
    }

    SetActorLocation(_chosenStartPos);
    baseLocation = _chosenStartPos;*/

    spawnPoints.Add(GetActorLocation());
    baseLocation = GetActorLocation();
}

/**
 * Returns a random valid spawn point.
 * Attempts to avoid points too close to the player if possible.
 * If no valid options exist, returns any available spawn point.
 */
FVector APickupFlyingTarget::GetRandomSpawnPoint() const
{
    if (spawnPoints.Num() == 0)
        return baseLocation;

    if (IsValid(trackedPlayer) && !trackedPlayer->IsActorBeingDestroyed())
    {
        FVector _playerLoc = trackedPlayer->GetActorLocation();

        TArray<FVector> _validPoints;
        _validPoints.Reserve(spawnPoints.Num());

        float _maxDist = 0.0f;
        for (const FVector& _point : spawnPoints)
        {
            float _dist = FVector::Dist(_playerLoc, _point);
            _maxDist = FMath::Max(_maxDist, _dist);
        }

        const float _distThreshold = _maxDist * 0.7f;

        for (const FVector& _point : spawnPoints)
        {
            float _dist = FVector::Dist(_playerLoc, _point);
            if (_dist >= _distThreshold)
                _validPoints.Add(_point);
        }

        if (_validPoints.Num() > 0)
            return _validPoints[FMath::RandRange(0, _validPoints.Num() - 1)];
    }

    return spawnPoints[FMath::RandRange(0, spawnPoints.Num() - 1)];
}

/**
 * Starts the escape behavior when the player exceeds the speed limit.
 * Calculates a takeoff height based on how much the player overspeeds,
 * disables collisions, and sets the escape target.
 */
void APickupFlyingTarget::StartEscape(float _playerSpeed)
{
    if (isEscaping) return;
    isEscaping = true;

    float _speed = _playerSpeed;

    GetWorldTimerManager().ClearTimer(escapeDelayTimer);

    GetWorldTimerManager().SetTimer(escapeDelayTimer, FTimerDelegate::CreateUObject(this, &APickupFlyingTarget::BeginEscapeAfterDelay, _speed), delayBeforeEscaping, false);
}

/**
 * Called when the object reaches its escape destination.
 * Disables escape state and starts a timer for respawn.
 */
void APickupFlyingTarget::OnEscapeReached()
{
    isEscaping = false;
    GetWorldTimerManager().ClearTimer(respawnTimer);
    GetWorldTimerManager().SetTimer(respawnTimer, this, &APickupFlyingTarget::Respawn, respawnDelay, false);
}

/**
 * Respawns the object at its chosen or base spawn point.
 * Resets all hover-related values and re-enables visibility and collision.
 */
void APickupFlyingTarget::Respawn()
{
    FVector _newPos = (spawnPoints.Num() > 0) ? chosenRespawnPoint : baseLocation;
    SetActorLocation(_newPos);
    baseLocation = _newPos;

    currentHoverOffset = 0.0f;
    targetHoverOffset = 0.0f;
    idleTime = 0.0f;

    SetActiveCollisionAndVisibility(true);
}

/**
 * Called after the escape delay expires.
 * Computes escape target and disables collision to start the escape movement.
 */
void APickupFlyingTarget::BeginEscapeAfterDelay(float _playerSpeed)
{
    chosenRespawnPoint = GetRandomSpawnPoint();

    const float _overRatio = FMath::Clamp((_playerSpeed - maxAllowedSpeed) / maxAllowedSpeed, 0.0f, 1.0f);
    const float _addedHeight = FMath::Lerp(0.0f, maxAdditionalHeight, _overRatio);

    escapeTarget = FVector(chosenRespawnPoint.X, chosenRespawnPoint.Y, GetActorLocation().Z + minTakeOffHeight + _addedHeight);

    SetActiveCollisionAndVisibility(false);
}

/**
 * Triggered when a player enters the detection sphere.
 * Starts tracking the player's movement speed.
 */
void APickupFlyingTarget::OnDetectionBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (trackedPlayer) return;
    ACharacter* _player = Cast<ACharacter>(OtherActor);
    if (!_player) return;

    trackedPlayer = _player;
    currentBaseOffsetZ = GetActorLocation().Z - baseLocation.Z;
}

/**
 * Triggered when the player leaves the detection sphere.
 * Stops tracking the player's speed and preserves current offset height.
 */
void APickupFlyingTarget::OnDetectionEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    ACharacter* _player = Cast<ACharacter>(OtherActor);
    if (!_player || _player != trackedPlayer) return;
    trackedPlayer = nullptr;

    currentBaseOffsetZ = GetActorLocation().Z - baseLocation.Z;
}

/**
 * Triggered when the player overlaps with the pickup collision.
 * Grants the reward and destroys the object (or prepares for respawn).
 */
void APickupFlyingTarget::OnPickupOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (isEscaping) return;
    ACharacter* _player = Cast<ACharacter>(OtherActor);
    if (!_player) return;

    //SetActiveCollisionAndVisibility(false);
    trackedPlayer = nullptr;
    //chosenRespawnPoint = GetRandomSpawnPoint();
    GetWorldTimerManager().ClearTimer(respawnTimer);
    RewardPlayer(_player);
    onCollected.Broadcast();
}

