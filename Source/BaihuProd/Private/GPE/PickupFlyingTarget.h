#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "PickupFlyingTarget.generated.h"

class USphereComponent;
class ACharacter;

UCLASS()
class APickupFlyingTarget : public AActor
{
	GENERATED_BODY()

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollected);

    UPROPERTY(EditAnywhere, BlueprintAssignable) FOnCollected onCollected;

    UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
    UPROPERTY(EditAnywhere) TObjectPtr<USphereComponent> pickupCollision;
    UPROPERTY(EditAnywhere) TObjectPtr<USphereComponent> detectionSphere;

    UPROPERTY(EditAnywhere, Category = "Settings|Speed", meta = (ToolTip = "Maximum allowed player speed before the object starts to fly away.")) float maxAllowedSpeed = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Speed", meta = (ToolTip = "Speed at which the object moves upward and escapes once triggered.")) float escapeMoveSpeed = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Height", meta = (ToolTip = "Maximum height offset the object reaches when the player is close to the speed limit.")) float maxHoverHeight = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Height", meta = (ToolTip = "Minimum height the object takes off from when escaping.")) float minTakeOffHeight = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Height", meta = (ToolTip = "Additional height added to the escape depending on how much the player exceeds the speed limit.")) float maxAdditionalHeight = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Respawn", meta = (ToolTip = "Delay before the object respawns after flying away.")) float respawnDelay = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Respawn", meta = (ToolTip = "Delay before the object start escaping.")) float delayBeforeEscaping = 1.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Respawn", meta = (ToolTip = "Possible spawn locations where the object can reappear. A random one will be chosen.")) TArray<FVector> spawnPoints;
    UPROPERTY(EditAnywhere, Category = "Settings|Idle", meta = (ToolTip = "Amplitude of the idle hover motion when the object is stationary.")) float idleHoverAmplitude = 0.0f;
    UPROPERTY(EditAnywhere, Category = "Settings|Idle", meta = (ToolTip = "Speed of the idle hover sine wave motion.")) float idleHoverSpeed = 0.0f;
    UPROPERTY(VisibleAnywhere, Category = "Debug", meta = (ToolTip = "Reference to the player currently being tracked for speed detection.")) TObjectPtr<ACharacter> trackedPlayer;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when interacting with the confucius retreat"))
    TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

    FVector baseLocation;
    FVector escapeTarget;        // location to move to while escaping (spawn point + height)
    FVector chosenRespawnPoint;  // chosen spawn point for this escape
    FTimerHandle respawnTimer;
    FTimerHandle escapeDelayTimer;
    bool isEscaping = false;
    float currentHoverOffset;
    float hoverInterpSpeed;      // interpolation speed for hover feedback
    float descendInterpSpeed;    // interpolation speed when returning to base
    float idleTime;
    float targetHoverOffset;
    float currentBaseOffsetZ;
	
public:	
	APickupFlyingTarget();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
    void TickEscapeMovement(float DeltaTime);
    void TickPlayerTracked(float DeltaTime);
    void TickIdleHover(float DeltaTime);
private:
    void InitializeSpawnPoints();
    FVector GetRandomSpawnPoint() const;
    void OnEscapeReached();
    void Respawn();
    void StartEscape(float _playerSpeed);
    void SetActiveCollisionAndVisibility(bool _isActive);
    UFUNCTION(BlueprintCallable) void RewardPlayer(ACharacter* _player);

    UFUNCTION() void BeginEscapeAfterDelay(float _playerSpeed);
    UFUNCTION() void OnDetectionBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    UFUNCTION() void OnDetectionEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
    UFUNCTION() void OnPickupOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};
