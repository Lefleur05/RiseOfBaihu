#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StalkingHuntSplineManager.generated.h"

class USplineComponent;
class AStalkingHint;
class AStalkedTarget;
class ABaseNode;

UCLASS()
class AStalkingHuntSplineManager : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<USplineComponent> spline;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Choosen class for the fx hint.")) TSubclassOf<AStalkingHint> stalkingHintClass;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Choosen class to be the target to retrieve.")) TSubclassOf<AStalkedTarget> stalkedTargetClass;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when interacting with the confucius retreat"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debug") TObjectPtr<AStalkedTarget> target;
	UPROPERTY(VisibleAnywhere, Category = "Debug") TArray<TObjectPtr<AStalkingHint>> spawnedHints;
	
public:	
	AStalkingHuntSplineManager();

protected:
	virtual void BeginPlay() override;
	UFUNCTION() void OnTargetDestroyed(AActor* _destroyedActor);

private:
	void InitializeSystem();

};
