#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "utility.h"
#include "MoveActorNode.generated.h"

USTRUCT(BlueprintType)
struct FMoveActorNodeData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<AActor> targetActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector targetLocation;
};

UCLASS()
class AMoveActorNode : public ABaseNode
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "List of actors and their target position")) TArray<FMoveActorNodeData> data;

public:
	virtual void Trigger() override;
	
};
