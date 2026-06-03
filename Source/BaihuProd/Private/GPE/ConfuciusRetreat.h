#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "../IA/InteractableInterface.h"
#include "ConfuciusRetreat.generated.h"

class ACharacter;

UCLASS()
class AConfuciusRetreat : public AActor, public IInteractableInterface
{
	GENERATED_BODY()



protected:
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when interacting with the confucius retreat"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)bool isPlayerInRange = false;
	
public:	
	AConfuciusRetreat();

private:
	//Reward the player
	UFUNCTION(BlueprintCallable) void RewardPlayerWithLore();

public:
	void Interact_Implementation() override;

};
