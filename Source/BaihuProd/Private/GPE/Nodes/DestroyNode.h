#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "DestroyNode.generated.h"

UCLASS()
class ADestroyNode : public ABaseNode
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "List of actors to destroy upon trigger"))
	TArray<TObjectPtr<AActor>> actorsToDestroy;

public:
	virtual void Trigger() override;
	
};
