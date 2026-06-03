#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "DelayNode.generated.h"

UCLASS()
class ADelayNode : public ABaseNode
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "The delay to wait")) float delay;

	UPROPERTY(VisibleAnywhere, Category = "Debugs") FTimerHandle timerHandle;

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	virtual void Trigger() override;
	void DelayedTrigger();
	
};
