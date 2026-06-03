#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "StalkedTarget.generated.h"

class USphereComponent;
class ACharacter;

UCLASS()
class AStalkedTarget : public AActor
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollected);

	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnCollected onCollected;

	UPROPERTY(EditAnywhere) TObjectPtr<USphereComponent> collisionSphere;
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when interacting with the confucius retreat"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

public:
	FORCEINLINE  void SetNodeToTrigger(ABaseNode* _nodeToTrigger) { nodeToTrigger = _nodeToTrigger; }
	
public:	
	AStalkedTarget();

protected:
	virtual void BeginPlay() override;
	UFUNCTION() void OnOverlapTargetBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
private:
	UFUNCTION(BlueprintCallable) void RewardStalkingHunt(ACharacter* _player);

};
