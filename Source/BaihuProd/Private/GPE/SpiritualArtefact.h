#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/SphereComponent.h>
#include "Nodes/BaseNode.h"
#include "SpiritualArtefact.generated.h"

class ASpiritualNode;


UCLASS()
class ASpiritualArtefact : public AActor
{
	GENERATED_BODY()
	
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStopNS);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollected);
	UPROPERTY(BlueprintAssignable, BlueprintType) FOnStopNS onStopNS;//event to stop block fx
	UPROPERTY(BlueprintAssignable, BlueprintType) FOnCollected onCollected;
protected:
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Debug") TArray<TObjectPtr<ASpiritualNode>> nodesToDestroy;// node to destroy the unlock artefact
	UPROPERTY(VisibleAnywhere) int maxCount = 3;// max number object to destroy
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite) bool canBeRecover;// can recover the artefact

	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;


public:
	FORCEINLINE FOnStopNS& OnStopNS() { return onStopNS; }
	FORCEINLINE int Count() { return nodesToDestroy.Num(); }
	FORCEINLINE bool CanAdd() { return Count() <= maxCount; }
	FORCEINLINE bool CanBeRecover() { return canBeRecover = Count() == 0; }

public:
	ASpiritualArtefact();

public:
	//add and remove node if being collected
	void AddNode(ASpiritualNode* _nodeToAdd);
	void RemoveDestroyedNode(ASpiritualNode* _nodeToAdd);
private:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	//Check and reward the player
	UFUNCTION(BlueprintCallable) void Reward(ACharacter* _player);
	void CheckRecover();

};
