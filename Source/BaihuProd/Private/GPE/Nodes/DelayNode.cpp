#include "GPE/Nodes/DelayNode.h"
#include "utility.h"

/// <summary>
/// EndPlay, will just remove a timer if it exists
/// </summary>
void ADelayNode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	WORLD->GetTimerManager().ClearTimer(timerHandle);
}

/// <summary>
/// Called when triggered by another node, will call the method "DelayedTrigger" after a given delay
/// </summary>
void ADelayNode::Trigger()
{
	TIMER(this, timerHandle, DelayedTrigger(), delay);
}

/// <summary>
/// Called when the timer runs out, triggering the parent's nodes
/// </summary>
void ADelayNode::DelayedTrigger()
{
	Super::Trigger();
}
