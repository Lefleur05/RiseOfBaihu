#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "UpdateAchievementNode.generated.h"

UCLASS()
class AUpdateAchievementNode : public ABaseNode
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "The id of the achievement to unlock / update"), BlueprintReadWrite)
	FString achievementID = "";
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "If checked, this achievement will be updated using a statistic, great for progressive achievements"), BlueprintReadWrite)
	bool hasStatistic = false;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (EditCondition = "hasStatistic", ToolTip = "The id of the statistic to add progress to"), BlueprintReadWrite)
	FString statisticID = "";
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (EditCondition = "hasStatistic", ToolTip = "If checked, it will add the progress to the current progress of the stat"), BlueprintReadWrite)
	bool isAdditive = false;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (EditCondition = "hasStatistic", ToolTip = "The progress to set / add to the stat"), BlueprintReadWrite)
	float progress = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (EditCondition = "hasStatistic", ToolTip = "The maximum progression for the stat"), BlueprintReadWrite)
	float maxProgress = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (EditCondition = "hasStatistic", ToolTip = "Should display the progress notification"), BlueprintReadWrite)
	bool showProgress = true;

public:
	virtual void Trigger() override;
};
