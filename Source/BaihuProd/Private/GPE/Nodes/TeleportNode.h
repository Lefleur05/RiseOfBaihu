#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "TeleportNode.generated.h"

UCLASS()
class ATeleportNode : public ABaseNode
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (ToolTip = "Should reset player velocity"))
	bool resetVelocity = true;

public:
	ATeleportNode();
	virtual void Trigger() override;
};
