#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include <Components/BoxComponent.h>
#include "NodeTriggerBox.generated.h"

UCLASS()
class ANodeTriggerBox : public ABaseNode
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (ToolTip = "A list of nodes to trigger after this node was triggered (End overlap version)"))
	TArray<TObjectPtr<ABaseNode>> nodesToTriggerOnEndOverlap;
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (ToolTip = "The trigger box"))
	TObjectPtr<UBoxComponent> triggerBox = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Should it only trigger once"))
	bool triggerOnceStart = false;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Should it only trigger once (End overlap version)"))
	bool triggerOnceEnd = false;
	bool wasTriggeredStart = false;
	bool wasTriggeredEnd = false;

public:
	ANodeTriggerBox();
	UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION() void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};
