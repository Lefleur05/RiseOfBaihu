#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "Components/BoxComponent.h"
#include "Bamboo.generated.h"

// Enum that defines how the bounce behaves
UENUM(BlueprintType)
enum class EBambooBounceType : uint8
{
	NormalBounce,
	SpeedBasedDistance,
	FixedDistanceSpeed
};

UCLASS()
class ABamboo : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> bambooMesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Enum that defines the type of the bounce.")) EBambooBounceType bounceType = EBambooBounceType::SpeedBasedDistance;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Vertical strength that the player will receive when colliding with the bounce"))
	float verticalBounceStrength = 800.0f; //Verical Strength of the bounce
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Forward strength that the player will receive when colliding with the bounce"))
	float forwardBounceStrength = 1200.0f; //Forward Strength of the bounce
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "This value will be added to the player velocity if they’re going too slow"))
	float minBounceSpeed = 600.0f; //Minimal speed if the player is too slow
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Max value of the speed, if the player exceed it, it will use this max speed.")) float maxBounceSpeed = 2500.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the bounce"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent> bambooBounceTrigger;//Trigger Zone

	UPROPERTY(VisibleAnywhere) FTimerHandle handle;
	
public:	
	ABamboo();

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	 //Overlap for using the bounce
	UFUNCTION() void OnBambooOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	void BambooLaunchPlayer(ACharacter* _character);

private:
	void RetriggerBambooBounce();
	void TriggerBambooNode();
	void NormalBambooBounce(FVector _playerForward, FVector _launchVelocity, ACharacter* _character);
	void BambooSpeedBaseDistance(FVector _playerForward, FVector _launchVelocity, ACharacter* _character, const float _effectiveSpeed);
	void BambooFixedDistanceSpeed(FVector _playerForward, FVector _launchVelocity, ACharacter* _character, const float _speedRatio);
	void BambooDeactivateStomp(ACharacter* _character);

};
