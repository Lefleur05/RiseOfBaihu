#include "GPE/Bounce.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "utility.h"
#include "Player/Component/StompComponent.h"
#include "Player/Component/DashComponent.h"
#include "Component/PlayerMovementComponent.h"

ABounce::ABounce()
{
    PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

    mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    mesh->SetupAttachment(RootComponent);

    bounceTrigger = CreateDefaultSubobject<UBoxComponent>("Bounce");
    bounceTrigger->SetupAttachment(RootComponent);
    bounceTrigger->OnComponentBeginOverlap.AddDynamic(this, &ABounce::OnOverlapBegin);
}

void ABounce::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);
    if (handle.IsValid())
        GetWorld()->GetTimerManager().ClearTimer(handle);
}

void ABounce::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (ACharacter* _character = Cast<ACharacter>(OtherActor))
    {
        if (fxToSpawn)
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), fxToSpawn, _character->GetActorLocation(), _character->GetActorRotation(), FVector(1.0f), true, true);

        LaunchPlayer(_character);
    }
}

void ABounce::LaunchPlayer(ACharacter* Character)
{
    if (!Character) return;

    UDashComponent* _dash = Character->FindComponentByClass<UDashComponent>();
    UPlayerMovementComponent* _movement = Character->FindComponentByClass<UPlayerMovementComponent>();
    if (!_dash || !_movement) return;

    // Stop stomp before bounce
    if (UStompComponent* _stomp = Character->FindComponentByClass<UStompComponent>())
    {
        if (_stomp->GetInStomp())
            _stomp->SetInStomp(false);
    }

    // Prepare player state
    _dash->ForceRefillDash();
    _movement->Velocity.Z = 0.0f;

    // Compute horizontal speed
    const FVector _playerVelocity = Character->GetVelocity();
    const float _horizontalSpeed = FVector(_playerVelocity.X, _playerVelocity.Y, 0.f).Size();
    const float _effectiveSpeed = FMath::Max(_horizontalSpeed, minBounceSpeed);

    // Forward direction with fallback
    FVector _playerForward = Character->GetActorForwardVector().GetSafeNormal();
    if (_playerForward.IsNearlyZero())
        _playerForward = GetActorForwardVector();

    FVector _launchVelocity = FVector::ZeroVector;

    switch (bounceType)
    {
    case EBounceType::NormalBounce:
        _launchVelocity = ComputeNormalBounce(_playerForward);
        Character->GetCharacterMovement()->Velocity = _launchVelocity;
        break;

    case EBounceType::SpeedBasedDistance:
        _launchVelocity = ComputeSpeedBasedBounce(_playerForward, _effectiveSpeed);
        Character->LaunchCharacter(_launchVelocity, false, true);
        break;

    case EBounceType::FixedDistanceSpeed:
    {
        const float _clampedSpeed = FMath::Clamp(_effectiveSpeed, minBounceSpeed, maxBounceSpeed);
        const float _speedRatio = (_clampedSpeed - minBounceSpeed) / (maxBounceSpeed - minBounceSpeed);
        _launchVelocity = ComputeFixedDistanceBounce(_playerForward, _speedRatio);
        Character->LaunchCharacter(_launchVelocity, false, true);
        break;
    }
    }

    TriggerNode();
}

FVector ABounce::ComputeNormalBounce(const FVector& _playerForward) const
{
    return FVector(_playerForward.X * forwardBounceStrength, _playerForward.Y * forwardBounceStrength, verticalBounceStrength);
}

FVector ABounce::ComputeSpeedBasedBounce(const FVector& _playerForward, float _effectiveSpeed) const
{
    FVector _launch = _playerForward * forwardBounceStrength * (_effectiveSpeed / forwardBounceStrength) * 0.2f;
    _launch.Z = verticalBounceStrength;
    return _launch;
}

FVector ABounce::ComputeFixedDistanceBounce(const FVector& _playerForward, float _speedRatio) const
{
    const float _speedInfluence = FMath::Lerp(0.7f, 1.4f, _speedRatio);
    FVector _launch = _playerForward * forwardBounceStrength * _speedInfluence * 0.3f;
    _launch.Z = verticalBounceStrength * _speedInfluence;
    return _launch;
}

void ABounce::RetriggerBounce()
{
    TArray<AActor*> _overlappingActors;
    bounceTrigger->GetOverlappingActors(_overlappingActors, ACharacter::StaticClass());
    if (_overlappingActors.Num() > 0)
        LaunchPlayer(Cast<ACharacter>(_overlappingActors[0]));
}

void ABounce::TriggerNode()
{
    if (IsValid(nodeToTrigger))
        nodeToTrigger->Trigger();
}

void ABounce::Bounce(AActor* _otherActor)
{
    if (ACharacter* _character = Cast<ACharacter>(_otherActor))
        LaunchPlayer(_character);
}