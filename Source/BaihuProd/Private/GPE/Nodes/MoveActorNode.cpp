#include "GPE/Nodes/MoveActorNode.h"

/// <summary>
/// Called when triggered by another node, will teleports every actor from the list to their associated location
/// </summary>
void AMoveActorNode::Trigger()
{
	for (FMoveActorNodeData& _moveActorData : data)
		if (_moveActorData.targetActor)
			_moveActorData.targetActor->SetActorLocation(_moveActorData.targetLocation);
	Super::Trigger();
}
