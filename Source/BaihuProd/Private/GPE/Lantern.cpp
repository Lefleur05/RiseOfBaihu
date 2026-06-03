#include "GPE/Lantern.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GPE/LightHuntManager.h"
#include <Kismet/GameplayStatics.h>

/// <summary>
/// Constructor
/// </summary>
ALantern::ALantern()
{
    PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
    mesh = CreateDefaultSubobject<UStaticMeshComponent>("mesh");
    triggerZone = CreateDefaultSubobject<USphereComponent>("TriggerZone");

    mesh->SetupAttachment(RootComponent);
    triggerZone->SetupAttachment(mesh);
    triggerZone->OnComponentBeginOverlap.AddDynamic(this, &ALantern::OnPlayerEnter);
}

/// <summary>
/// Called when the player enters collisions with this actor, activating the light of this actor and calling a method in the referenced manager
/// </summary>
void ALantern::OnPlayerEnter(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if(isActivated) return;

    ACharacter* _player = Cast<ACharacter>(OtherActor);
    if (_player)
    {
        isActivated = true;

        if (managerRef)
            managerRef->OnGPEActivated(this);

        onActiveNS.Broadcast();
    }
}

/// <summary>
/// This is called by the manager to reset the current light to its default state
/// </summary>
void ALantern::ResetGPE()
{
    isActivated = false;
    onStopNS.Broadcast();
    UKismetSystemLibrary::PrintString(this, "STOP");
}

void ALantern::SetGPEActive()
{
    isActivated = true;
    onActiveNS.Broadcast();
}



