#include "GPE/Nodes/DataLayerNode.h"
#include "utility.h"
#include <WorldPartition/DataLayer/DataLayerSubsystem.h>
#include <WorldPartition/DataLayer/DataLayerManager.h>

/// <summary>
/// Called when triggered by another node, will change the status of a given world partition layer to a given status
/// </summary>
void ADataLayerNode::Trigger()
{
	TOP<UDataLayerManager> _manager = UDataLayerManager::GetDataLayerManager(WORLD);
	if (_manager)
	{
		const UDataLayerInstance* _instance = _manager->GetDataLayerInstanceFromAsset(targetLayer);
		if (_instance)
			_manager->SetDataLayerInstanceRuntimeState(_instance, newLayerState, isRecursive);
	}
	Super::Trigger();
}
