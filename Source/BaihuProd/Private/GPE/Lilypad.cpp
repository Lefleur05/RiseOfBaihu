#include "GPE/Lilypad.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "utility.h"
#include "Player/Component/StompComponent.h"
#include "Player/PlayerCharacter.h"
#include "Component/PlayerMovementComponent.h"
#include "Player/Component/DashComponent.h"

ALilypad::ALilypad()
{
	PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
    mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    mesh->SetupAttachment(RootComponent);
    bounceTrigger = CreateDefaultSubobject<UBoxComponent>("Bounce");
    bounceTrigger->SetupAttachment(RootComponent);
    bounceTrigger->OnComponentBeginOverlap.AddDynamic(this, &ALilypad::OnOverlapBeginLilypad);

    firstVerticalVounceStrenght = verticalBounceStrength;
    verticalBounceStrength *= 1.4f;
}

void ALilypad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);
    if (handle.IsValid())
        WORLD->GetTimerManager().ClearTimer(handle);
}

void ALilypad::OnOverlapBeginLilypad(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // Check if collider is player
    if (APlayerCharacter* _character = Cast<APlayerCharacter>(OtherActor))
        LaunchPlayer(_character);
}

void ALilypad::RetriggerBounce()
{
    TArray<AActor*> _overlappingActors;
    bounceTrigger->GetOverlappingActors(_overlappingActors, APlayerCharacter::StaticClass());
    if (_overlappingActors.Num() <= 0) return;
    LaunchPlayer(Cast<APlayerCharacter>(_overlappingActors[0]));
}

void ALilypad::LaunchPlayer(APlayerCharacter* _character)
{
    // Get componenents & check their validity
    UPlayerMovementComponent* _movement = _character->FindComponentByClass<UPlayerMovementComponent>();
    UDashComponent* _dash = _character->GetDashComponent();
    UStompComponent* _stomp = _character->FindComponentByClass<UStompComponent>();
    if (!_movement || !_dash || !_stomp) return;

    float _verticalStrenght = _stomp->GetInStomp() ? verticalBounceStrength : firstVerticalVounceStrenght;

    // Prepare player state for bounce
    _dash->ForceRefillDash();
    _stomp->SetInStomp(false);
    _movement->Velocity.Z = 0.0f;

    // Computing launch velocity
    FVector _launchVelocity;
    _launchVelocity.Z = _verticalStrenght;

    // Launching character
    _character->LaunchCharacter(_launchVelocity, false, true);

    // Triggering again if something went wrong
    TIMER(this, handle, RetriggerBounce(), 0.05f);
}

