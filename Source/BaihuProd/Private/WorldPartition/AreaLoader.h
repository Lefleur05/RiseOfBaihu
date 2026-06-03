#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/WorldPartitionStreamingSourceComponent.h"
#include "AreaLoader.generated.h"

UCLASS()
class AAreaLoader : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere) TObjectPtr<UWorldPartitionStreamingSourceComponent> worldPartitionStreamingSource = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Defines whether the area loader starts loading the area on the beginplay, or not")) bool currentStatus = false;

public:	
	AAreaLoader();

protected:
	void UpdateStatus();

public:
	void SetStatus(const bool& _enabled);
	void ToggleStatus();
};
