#include "WorldPartition/AreaLoader.h"
#include "AreaLoader.h"

/// <summary>
/// Constructor
/// </summary>
AAreaLoader::AAreaLoader()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	worldPartitionStreamingSource = CreateDefaultSubobject<UWorldPartitionStreamingSourceComponent>("StreamingSource");
	AddOwnedComponent(worldPartitionStreamingSource);
}

/// <summary>
/// Called to change the world partition streaming component status
/// </summary>
void AAreaLoader::UpdateStatus()
{
	if (currentStatus) worldPartitionStreamingSource->EnableStreamingSource();
	else worldPartitionStreamingSource->DisableStreamingSource();
}

/// <summary>
/// Called to set the status for the world partition streaming component
/// </summary>
void AAreaLoader::SetStatus(const bool& _enabled)
{
	currentStatus = _enabled;
	UpdateStatus();
}

/// <summary>
/// Used to toggle the current status of the world partition streaming component
/// </summary>
void AAreaLoader::ToggleStatus()
{
	currentStatus = !currentStatus;
	UpdateStatus();
}
