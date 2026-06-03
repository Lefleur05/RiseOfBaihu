#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/DataAsset/DashDataAsset.h"
#include "PawnDashComponent.generated.h"

class APlayerPawn;
class UPlayerPawnMovementComponent;
class UHookComponent;


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UPawnDashComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerPawn> pawn = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerPawnMovementComponent> playerMovement = nullptr;
	UPROPERTY()TObjectPtr<UHookComponent> hookComponent = nullptr;

	UPROPERTY(EditAnywhere) TObjectPtr<UDashDataAsset> dataAsset = nullptr;

	UPROPERTY(EditAnywhere, Category = "Dash") bool canDash = true;
	UPROPERTY(EditAnywhere, Category = "Dash") bool inDash = false;

	UPROPERTY(EditAnywhere, Category = "Dash") float currentDashDistance = 100.0f;

	//UPROPERTY(EditAnywhere, Category = "Dash| Hold") bool useHoldDash = true;
	//UPROPERTY(EditAnywhere, Category = "Dash| Hold") float maxHoldDashDistance = 1000.0f;
	//UPROPERTY(EditAnywhere, Category = "Dash| Hold") float maxTimeHold = 0.2f;
	UPROPERTY(EditAnywhere, Category = "Dash| Hold") bool isBlocked = false;
	UPROPERTY(EditAnywhere, Category = "Dash| Hold") FVector initalDashTargetLoc = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash| Hold") float currentTimeHold = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Dash") float currentDashTime = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Dash") FVector currentDashTargetLoc = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash") FVector startDashVelocity = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash") FVector startLocation = FVector(0.0f);

	UPROPERTY(EditAnywhere, Category = "Dash") FTimerHandle dash;
	UPROPERTY(EditAnywhere, Category = "Dash") FTimerHandle dashCoolDown;

public:
	FORCEINLINE bool GetInDash() { return inDash; }

public:
	UPawnDashComponent();

public:
	void StartDash();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

private:
	void Init();
	void Dash();
	void EndDash();
	bool LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug = false);

public:
	void EndDashCoolDown();
	UFUNCTION() void DesactivateDash();
	UFUNCTION() void ActivateDash();
	UFUNCTION() void ResetTimerDash();
};
