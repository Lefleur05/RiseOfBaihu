#include "GPE/StalkingHint.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"

AStalkingHint::AStalkingHint()
{
	PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
   /* triggerBox = CreateDefaultSubobject<UBoxComponent>("TriggerBox");
    triggerBox->SetupAttachment(RootComponent);
    triggerBox->InitBoxExtent(FVector(100.0f));
    triggerBox->SetCollisionProfileName("OverlapAllDynamic");*/

    isActive = false;
}

//void AStalkingHint::OnOverlapHintBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
//{
//    if (isActive) return;
//
//    ACharacter* _player = Cast<ACharacter>(OtherActor);
//    if (_player)
//    {
//        isActive = true;
//    }
//}



