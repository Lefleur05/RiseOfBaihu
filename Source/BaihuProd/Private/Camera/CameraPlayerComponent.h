#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include <GameFramework/SpringArmComponent.h>
#include "DataAsset/CameraDataAsset.h"
#include <Player/PlayerCharacter.h>
#include "CameraPlayerComponent.generated.h"

class APlayerCharacter;
class ACustomPlayerCameraManager;

USTRUCT()
struct FAnimations
{
	GENERATED_BODY()

	UPROPERTY() FTimerHandle idle;
	UPROPERTY() FTimerHandle stomp;
};

UCLASS()
class UCameraPlayerComponent : public UCameraComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> springArm;

	UPROPERTY(EditAnywhere, Category = "State|Data") TMap<TEnumAsByte<EStateBaihu>, UCameraDataAsset*> stateData;
	UPROPERTY(EditAnywhere, Category = "State|Data") TObjectPtr<UCameraDataAsset> currentStateData;
	UPROPERTY(EditAnywhere, Category = "State|Data") TEnumAsByte<EStateBaihu> currentStateOfBaihu;

	TMap<TEnumAsByte<EStateBaihu>, TFunction<void()>> animStateCallback;
	//TMap<TEnumAsByte<EStateBaihu>, TFunction<void()>> lastAnimStateCallback;

	UPROPERTY(EditAnywhere, Category = "Shake") TMap<FString, TSubclassOf<UCameraShakeBase>> shake;

	UPROPERTY(VisibleAnywhere) FAnimations animations;
	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> playerOwner;

	UPROPERTY(EditAnywhere, Category = "Focus Offset") float focusOffsetRight = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Focus Offset") float focusOffsetUp = 0.0f;

	UPROPERTY(VisibleAnywhere, Category = "Settings") float distanceSpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Settings") float probeSizeSpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Settings") float alphaCameraPosition;
	UPROPERTY(VisibleAnywhere, Category = "Settings") float speedOfSpringArmAnimation;
	UPROPERTY(VisibleAnywhere, Category = "Settings") float speedOfFOVAnimation;
	UPROPERTY(EditAnywhere, Category = "Settings") TArray<TEnumAsByte<EObjectTypeQuery>> focusLayers;

	UPROPERTY(/*VisibleAnywhere, Category = "Settings|Transform"*/)FVector  relativeLocationCamera;
	UPROPERTY(/*VisibleAnywhere, Category = "Settings|Transform"*/)FRotator relativeRotationCamera;
	UPROPERTY(EditAnywhere, Category = "Settings|Animation") float delayIdleAnimation;
	UPROPERTY(VisibleAnywhere, Category = "Settings|Manager") TObjectPtr<ACustomPlayerCameraManager> playerCameraManager;

	UPROPERTY() float constantForIdle = 0.0f;
	UPROPERTY() float clampForStomp = 280.0f;
	UPROPERTY() float stompPitchForce = 50.0f;

	UPROPERTY(EditAnywhere) bool useClamp = true;
	UPROPERTY(EditAnywhere) bool useIdleAnimation = true;

	UPROPERTY() float targetFOV;

	UPROPERTY() TObjectPtr<AActor> currentFocusTarget = nullptr;
	UPROPERTY() TObjectPtr<AActor> specificFocusTarget = nullptr;
	UPROPERTY() FTimerHandle focusHandleTarget;
	UPROPERTY() FTimerHandle focusHandleFocus;
	UPROPERTY() FTimerHandle resetCameraLocHandle;
	UPROPERTY() FTimerHandle focusSpecificHandle;
	UPROPERTY() FTimerHandle stopFocusSpecificHandle;
	UPROPERTY() bool toggleFocus = false;
	UPROPERTY() bool enableDataSettings = true;

public:
	UCameraPlayerComponent();

	#pragma region GETTERS
public:
	FORCEINLINE TObjectPtr<APlayerCharacter>  GetPlayerOwner() { return playerOwner; }
	FORCEINLINE  TObjectPtr<ACustomPlayerCameraManager> GetCameraManager() { return playerCameraManager; }
	#pragma endregion

public:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
private:
	void Init();
	void InitCallbacks();

	#pragma region UPDATING METHODS
	void UpdateFOV();
	void UpdateCameraPosition();
	void UpdateCameraRotation();
	void UpdateSpringArmLenght();
	void UpdateSpringArmProbeSize();
	#pragma endregion

	#pragma region STATE METHOD
	/// <summary>
	/// This Methods need to be execute when the current state of baihu change to "STOMP"
	/// </summary>
	void StompState();
	void StompAnim();
	/// <summary>
	/// This Methods need to be execute when the current state of baihu change to "IDLE"
	/// </summary>
	void IdleState();
	void IdleAnim();
	#pragma endregion

	/// <summary>
	/// Need To Be Called when the current State Changed , this method will set all the values to the new state data asset values
	/// </summary>
	/// <param name="_state"></param>
	void SetData(const TEnumAsByte<EStateBaihu>& _state);
	/// <summary>
	/// Executes methods that cannot be present in state data assets (Camera Data Asset)
	/// </summary>
	/// <param name="_currentStateOfBaihu"></param>
	UFUNCTION() void ExecuteCurrentStateAnimation(TEnumAsByte<EStateBaihu> _currentStateOfBaihu);
	// Changing in progress, might need to remove this function
	//UFUNCTION() void ExecuteLastAnimation(TEnumAsByte<EStateBaihu> _lastStateOfBaihu); // Used only for the stomp state to reset camera WIP to change

public:
	UFUNCTION(BlueprintCallable) void UpdateMotionBlur(bool _value);
	UFUNCTION(BlueprintCallable) void ActivateClamp();
	UFUNCTION(BlueprintCallable) void DeactivateClamp();
	UFUNCTION(BlueprintCallable) void UseIdleAnimation(bool _useIdleAnim);

	UFUNCTION() void ResetCameraLoc(); // Set camera loc to the forward of the player

	UFUNCTION() void StartFocus(); // Launch Timer to focus and update closest point
	UFUNCTION() void SetFocusTarget(); // Update Closest Point
	UFUNCTION() void FocusOnInterest(); // Focus the closest point
	UFUNCTION() void EndFocus(); // Stop previous timer
	void LaunchFocusOnSpecificActor(AActor* _toFocus, float _time); // 3 next function used by the Jade Challenge
	void FocusOnSpecificActor();
	void StopFocusOnSpecificActor();

	UFUNCTION() void ResetIdleState(const FInputActionValue& _value);

private:
	// Set necessary clamp with base value
	void SetRequireClamp();
	void SetClampForState(float _clampMin, float _clampMax);
	void LerpResetCameraLoc(); // Smoothen the camera loc reset
};