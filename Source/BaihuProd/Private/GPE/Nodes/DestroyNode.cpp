#include "GPE/Nodes/DestroyNode.h"
#include "DestroyNode.h"

/// <summary>
/// Called when triggered by another node, will destroy every actor in the list
/// </summary>
void ADestroyNode::Trigger()
{
	for (TOP<AActor> _actor : actorsToDestroy)
		if (_actor)
			_actor->Destroy();
	Super::Trigger();
}
