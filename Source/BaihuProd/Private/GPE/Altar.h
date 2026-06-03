#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Nodes/BaseNode.h"
#include "Altar.generated.h"

UCLASS()
class AAltar : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta=(ToolTip="Duration that allows the player to go through obstacles with the “Altar” Collision Layer"))
	float intangibilityDuration = 3.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Custom propulsion strength that the player will receive when colliding with the altar"))
	float propulsionStrength = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "This value will be added to the vertical velocity of the player when collided with the altar"))
	float height = 25.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the altar"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") TObjectPtr<ACharacter> targetReference = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<UMaterialInterface> translucentMaterial = nullptr;
	/*UPROPERTY(VisibleAnywhere) TObjectPtr<UMaterialInterface> playerMaterial0 = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UMaterialInterface> playerMaterial1 = nullptr;*/
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UMaterialInterface>> allMaterials;
	UPROPERTY(VisibleAnywhere) float retryInterval;

	FTimerHandle retryTimerHandle;
	FTimerHandle revertTimerHandle;
	FVector velocity;

public:	
	AAltar();

protected:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

private:
	void LaunchTarget();
	void SetCharacterSettings(bool _isIntangible);
	void SetIntangibilityMaterial();
	void ResetMaterial();
	bool IsCharacterStuck() const;
	void AttemptRevertTangibility();
	bool PushCharacterOut(ACharacter* _actorToPush);
	bool FindGuaranteedSafeLocation(ACharacter* _character, FVector& _outLocation);

};
