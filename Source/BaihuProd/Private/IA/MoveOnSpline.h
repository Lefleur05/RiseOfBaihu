#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SplineSpirit.h"
#include "DataAsset/RouteParameters.h"

#include "MoveOnSpline.generated.h"

UENUM(BlueprintType)
enum class ESpiritState : uint8
{
	SS_NONE ,
	SS_WALK,
	SS_SLOWDOWN,
	SS_RUN
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UMoveOnSpline : public UActorComponent
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChangeState, ESpiritState, _state);
	FOnChangeState onChangeState;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReturnedWalk);
	FOnReturnedWalk onReturnedWalk;

	UPROPERTY(EditAnywhere) TObjectPtr<AActor> ownerRef = nullptr;
	UPROPERTY(EditAnywhere) float splineWalkSpeed = 500.0f;
	UPROPERTY(EditAnywhere) float splineRunSpeed = 1000.0f;
	UPROPERTY(EditAnywhere) float currentSpeed = 0.0f;
	UPROPERTY(VisibleAnywhere) float currentSlowTime = 0.0f;
	UPROPERTY(EditAnywhere) float timeToSlowDown = 2.0f;
	UPROPERTY(EditAnywhere) float timeToStartSlowDown = 2.0f;
	UPROPERTY(EditAnywhere) float distanceAlongSpline = 0.0f;
	UPROPERTY(EditAnywhere) float turnSpeedMultiplier = 0.3f;
	UPROPERTY(EditAnywhere) float turnAroundDuration =0.4f;

	UPROPERTY(EditAnywhere) float acceleration = 0.8;
	UPROPERTY(EditAnywhere) bool needToReverse = false;
	UPROPERTY(EditAnywhere) bool canReverse = true;
	UPROPERTY(EditAnywhere) bool canLoop = true;
	UPROPERTY() bool alreadyTurned = false;



	bool isTurning = false;

	

	UPROPERTY(EditAnywhere)TSubclassOf<ASplineSpirit>toSpawn;

	UPROPERTY(VisibleAnywhere) bool needToSlowDown = false;
	UPROPERTY(VisibleAnywhere) bool isFleeing = false;
	//UPROPERTY(VisibleAnywhere) TEnumAsByte<ESpiritState> currentState = ESpiritState::SS_WALK;
	UPROPERTY(VisibleAnywhere) ESpiritState currentState = ESpiritState::SS_WALK;

	UPROPERTY(EditAnywhere) bool canMove = true;

	UPROPERTY() FTimerHandle timerResetFlee = FTimerHandle();
	UPROPERTY() FTimerHandle timerSlowDown = FTimerHandle();
protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<URouteParameters> parameters;
	UPROPERTY(EditAnywhere,BlueprintReadWrite) TObjectPtr<ASplineSpirit> spline = nullptr;
public:
	FOnChangeState& GetOnChangeState() { return onChangeState; }
	FOnReturnedWalk& GetOnReturnedWalk() { return onReturnedWalk; }

public:
	void SetSplineWalkSpeed(float _newSpeed) { splineWalkSpeed = _newSpeed; currentSpeed = splineWalkSpeed;	}
	void SetSplineRunSpeed(float _newSpeed) { splineRunSpeed = _newSpeed; }
	void SetTimeToSlowDown(float _newTime) { timeToSlowDown = _newTime; }
	void SetTimeToStartSlowDown(float _newTime) { timeToStartSlowDown = _newTime; }
	UFUNCTION(BlueprintCallable) void SetSpline(ASplineSpirit* _spline) { spline = _spline; }
	UFUNCTION(BlueprintCallable) void SetCanMove(bool _value) { canMove = _value; }
	UFUNCTION(BlueprintCallable) void SetParameters(URouteParameters* _parameters) {  parameters=_parameters; }

	UFUNCTION(BlueprintCallable) bool GetIsFleeing() { return isFleeing; }
	UFUNCTION(BlueprintCallable) bool GetNeedToReverse() { return needToReverse; }
	UFUNCTION(BlueprintCallable) ESpiritState GetState() {return currentState; }
	UFUNCTION(BlueprintCallable) float TimeToSlowDown() {return timeToSlowDown; }
	UFUNCTION(BlueprintCallable) bool GetCanMove() { return canMove; }
	UFUNCTION(BlueprintCallable) ASplineSpirit* GetSpline() { return spline; }
	FORCEINLINE float GetCurrentSpeed() { return currentSpeed; }
	FORCEINLINE float GetDistanceAlongSpline() { return distanceAlongSpline; }

public:	
	UMoveOnSpline();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void MoveOnSpline(float _deltaTime);
	void LaunchDecreaseSpeed();
	void DecreaseSpeed();
	void UpdateSplineSpeed(float DeltaTime);
	virtual void EndPlay(const EEndPlayReason::Type _end)override;


public:
	UFUNCTION() void StartFlee(bool _needReverse);
	UFUNCTION() void StopFlee();
	UFUNCTION(BlueprintCallable)void GenerateSpline();
	UFUNCTION(BlueprintCallable)void DrawParkour();
	UFUNCTION()void Turn();

};