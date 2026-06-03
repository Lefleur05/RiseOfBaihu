#include "GPE/Nodes/ZoneLoaderNode.h"

/// <summary>
/// Constructor
/// </summary>
AZoneLoaderNode::AZoneLoaderNode()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	worldPartitionStreamingSource = CreateDefaultSubobject<UWorldPartitionStreamingSourceComponent>("StreamingSource");
	AddOwnedComponent(worldPartitionStreamingSource);
}

/// <summary>
/// Updating the state of the world partition loader component
/// </summary>
void AZoneLoaderNode::UpdateStatus()
{
	if (currentStatus) worldPartitionStreamingSource->EnableStreamingSource();
	else worldPartitionStreamingSource->DisableStreamingSource();
}

/// <summary>
/// BeginPlay
/// </summary>
void AZoneLoaderNode::BeginPlay()
{
	Super::BeginPlay();
	UpdateStatus();
}

/// <summary>
/// Called when triggered by another node, will change the current state based on parameters
/// </summary>
void AZoneLoaderNode::Trigger()
{
	if (type == EZoneLoaderNodeType::TOGGLE)
		currentStatus = !currentStatus;
	else
		currentStatus = type == EZoneLoaderNodeType::LOAD;
	UpdateStatus();
	Super::Trigger();
}
