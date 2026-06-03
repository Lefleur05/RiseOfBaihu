#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "ManualToggleNode.generated.h"

UCLASS()
class AManualToggleNode : public ABaseNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Is the node enabled")) bool isEnabled = false;
	
public:
	virtual void Trigger() override;
};
