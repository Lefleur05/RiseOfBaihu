#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "Components/WorldPartitionStreamingSourceComponent.h"
#include "ZoneLoaderNode.generated.h"

UENUM()
enum EZoneLoaderNodeType
{
	TOGGLE,
	LOAD,
	UNLOAD
};

UCLASS()
class AZoneLoaderNode : public ABaseNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<UWorldPartitionStreamingSourceComponent> worldPartitionStreamingSource = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Defines the behavior of the node when triggered")) TEnumAsByte<EZoneLoaderNodeType> type = EZoneLoaderNodeType::TOGGLE;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Defines whether the area loader starts loading the area on the beginplay, or not")) bool currentStatus = false;

public:
	AZoneLoaderNode();

private:
	void UpdateStatus();
	virtual void BeginPlay() override;

public:
	virtual void Trigger() override;
	
};
