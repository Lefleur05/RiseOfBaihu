#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Nodes/BaseNode.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Bounce.generated.h"

UENUM(BlueprintType)
enum class EBounceType : uint8
{
    NormalBounce,
    SpeedBasedDistance,
    FixedDistanceSpeed
};

UCLASS()
class ABounce : public AActor
{
    GENERATED_BODY()

protected:
    UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
    UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent> bounceTrigger;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Enum that defines the type of the bounce.")) EBounceType bounceType = EBounceType::SpeedBasedDistance;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Vertical strength applied to the player on bounce.")) float verticalBounceStrength = 800.0f;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Forward strength applied to the player on bounce."))float forwardBounceStrength = 1200.0f;
    UPROPERTY(EditAnywhere, Category = "Settings",meta = (ToolTip = "Minimum speed used if the player is moving too slowly."))float minBounceSpeed = 600.0f;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Maximum speed cap for bounce calculation."))float maxBounceSpeed = 2500.0f;
    UPROPERTY(EditAnywhere, Category = "Settings",meta = (ToolTip = "Optional node triggered on bounce (e.g. sound)."))TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
    UPROPERTY(EditAnywhere, Category = "Settings",meta = (ToolTip = "FX to spawn."))TObjectPtr<UNiagaraSystem> fxToSpawn = nullptr;
    UPROPERTY(VisibleAnywhere) FTimerHandle handle;

public:
    ABounce();
    void LaunchPlayer(ACharacter* _character);
    void Bounce(AActor* _otherActor);

protected:
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,bool bFromSweep, const FHitResult& SweepResult);

private:
    void RetriggerBounce();
    void TriggerNode();

    FVector ComputeNormalBounce(const FVector& _playerForward) const;
    FVector ComputeSpeedBasedBounce(const FVector& _playerForward, float _effectiveSpeed) const;
    FVector ComputeFixedDistanceBounce(const FVector& _playerForward, float _speedRatio) const;
};