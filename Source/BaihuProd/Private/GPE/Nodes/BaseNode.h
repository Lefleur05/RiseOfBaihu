#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "utility.h"
#include "BaseNode.generated.h"

UCLASS(Abstract)
class ABaseNode : public AActor
{
	GENERATED_BODY()
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTriggered);

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (ToolTip = "A list of nodes to trigger after this node was triggered"))
	TArray<TObjectPtr<ABaseNode>> nodesToTrigger;
	UPROPERTY(BlueprintReadWrite, BlueprintAssignable) FOnTriggered onTriggered;

public:
	FORCEINLINE FOnTriggered& OnTriggered() { return onTriggered; }

public:	
	ABaseNode();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable) virtual void Trigger();

};
