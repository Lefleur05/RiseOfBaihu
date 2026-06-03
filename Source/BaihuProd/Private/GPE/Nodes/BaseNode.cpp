#include "GPE/Nodes/BaseNode.h"

/// <summary>
/// Constructor
/// </summary>
ABaseNode::ABaseNode()
{
	PrimaryActorTick.bCanEverTick = true;
}

/// <summary>
/// BeginPlay
/// </summary>
void ABaseNode::BeginPlay()
{
	Super::BeginPlay();
}

/// <summary>
/// Tick
/// </summary>
void ABaseNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

/// <summary>
/// Trigger, will just trigger every nodes in the list
/// </summary>
void ABaseNode::Trigger()
{
	for (TOP<ABaseNode> _node : nodesToTrigger)
		_node->Trigger();
	onTriggered.Broadcast();
}
