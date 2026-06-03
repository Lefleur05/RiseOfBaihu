#include "GPE/Nodes/NodeTriggerBox.h"
#include <Player/PlayerCharacter.h>

/// <summary>
/// Constructor
/// </summary>
ANodeTriggerBox::ANodeTriggerBox()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	triggerBox = CreateDefaultSubobject<UBoxComponent>("TriggerBox");
	triggerBox->SetupAttachment(RootComponent);
	triggerBox->OnComponentBeginOverlap.AddDynamic(this, &ANodeTriggerBox::OnOverlapBegin);
	triggerBox->OnComponentEndOverlap.AddDynamic(this, &ANodeTriggerBox::OnOverlapEnd);
}

/// <summary>
/// Called when triggered by another node, will trigger the parent method "trigger" when the player characters enters collisions with this trigger box
/// </summary>
void ANodeTriggerBox::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!Cast<APlayerCharacter>(OtherActor)) return;
	if (triggerOnceStart && wasTriggeredStart)
		return;
	wasTriggeredStart = true;
	Trigger();
}

/// <summary>
/// Called when triggered by another node, will trigger the method "trigger" for the nodes present in the exit array when the player characters exits collisions with this trigger box
/// </summary>
void ANodeTriggerBox::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!Cast<APlayerCharacter>(OtherActor)) return;
	if (triggerOnceEnd && wasTriggeredEnd)
		return;
	wasTriggeredEnd = true;
	for (TOP<ABaseNode> _node : nodesToTriggerOnEndOverlap)
		_node->Trigger();
}