#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include <GameFramework/FloatingPawnMovement.h>

#include "AITypes.h"

#include "TrackingEffect.generated.h"

class AAIController;
class ASpirit;
UCLASS()
class ATrackingEffect : public APawn
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFollow);
	FOnFollow onFollow;

	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> myMesh = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UFloatingPawnMovement> movement = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<ASpirit> spiritRef = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<AActor> playerRef = nullptr;
	UPROPERTY() TObjectPtr<AAIController> controllerRef = nullptr;

	UPROPERTY(EditAnywhere) float distanceMax = 1500.0f;
	
	UPROPERTY(VisibleAnywhere) bool hasStopMovement = false;
	UPROPERTY(VisibleAnywhere) bool hasToSlowDown = false;

	UPROPERTY(EditAnywhere) TArray<TEnumAsByte<EObjectTypeQuery>> groundLayer = {};

	UPROPERTY(VisibleAnywhere) float speed = 2000;

	UPROPERTY() FVector previousLoc = FVector(0);

	UPROPERTY()FTimerHandle trackTimer;

public:
	void SetPlayerRef(AActor* _actor) { playerRef = _actor; }

public:
	ATrackingEffect();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	UFUNCTION() void MoveToSpirit();
	void VerifyDistance();
	UFUNCTION() void AdaptToGround();
	void DebugLockedPosition();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
public:
	void SetSpiritRef(ASpirit* _spirit);
};