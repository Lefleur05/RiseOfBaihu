#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"
#include "DataLayerNode.generated.h"

UCLASS()
class ADataLayerNode : public ABaseNode
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "The layer to change mode of"))
	UDataLayerAsset* targetLayer;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "The new state for the data layer"))
	EDataLayerRuntimeState newLayerState = EDataLayerRuntimeState::Unloaded;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Is the update Recursive"))
	bool isRecursive = false;

public:
	virtual void Trigger() override;
};
