#include "GPE/Nodes/ManualToggleNode.h"

/// <summary>
/// Called when triggered by another node, will trigger the nodes from the parent list ONLY if the parameter variable allows it
/// </summary>
void AManualToggleNode::Trigger()
{
	if (!isEnabled) return;
	Super::Trigger();
}
