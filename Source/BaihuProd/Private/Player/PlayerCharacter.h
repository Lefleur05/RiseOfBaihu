// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include <GameFramework/SpringArmComponent.h>
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "Component/PlayerMovementComponent.h"
#include "Player/DataAsset/PlayerDataAsset.h"
#include "Player/Component/DashComponent.h"
#include "Player/Component/StompComponent.h"
#include "Player/Component/AgilityComponent.h"
#include "Player/Component/PropulsionComponent.h"
#include <NiagaraComponent.h>
#include "Components/PostProcessComponent.h"
#include "PlayerCharacter.generated.h"


UENUM()
enum EStateBaihu
{
	NONE,
	IDLE,
	WALK,
	RUN,
	SPRINT,
	BRAKE,
	HOOK,
	STOMP,
	SLOW,
	PROPULSION,
	AGILITY,
	CROUCH,
	SLIDE,
	DASH,
	MAX
};

class UCameraPlayerComponent;
class UHookComponent;
class ULifeComponent;
class UBoxComponent;
class USpeedLineParticuleComponent;
class UShieldComponent;

UCLASS()
class APlayerCharacter : public ACharacter
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNewState, TEnumAsByte<EStateBaihu>, _newState);
	FOnNewState onNewState;


	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPause);
	FOnPause onPause;

	//Camera
	UPROPERTY(EditAnywhere)TObjectPtr<USpringArmComponent> springArm = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UCameraComponent> camera = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UCameraPlayerComponent> cameraParams = nullptr;
	//UPROPERTY(EditAnywhere) TObjectPtr<UCameraComponent> camera = nullptr;

	//UPROPERTY(EditAnywhere)TObjectPtr<UNiagaraComponent> speedLineNiagaraComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UPostProcessComponent> postProcessComponent = nullptr;

public:

	//DataAsset
	UPROPERTY(EditAnywhere , BlueprintReadOnly) TObjectPtr<UPlayerDataAsset> dataAsset = nullptr;

	/*//Body Collision
	//UPROPERTY(EditAnywhere, BlueprintReadOnly) TObjectPtr<UBoxComponent> bodyCollision = nullptr;
	//boxExtent = FVector(90.0f, 25.0f, 30.0f);
	//boxLocation = FVector(10.0f, 0.0f, 36.0f);
	
	//Input
	/*UPROPERTY(EditAnywhere) TObjectPtr<UInputMappingContext> mapping = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> moveAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> jumpAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> lookAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> sprintAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> crouchSlideAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> pauseAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> interactAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> stompAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> inventoryAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> agilityAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> dashAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> hookAction = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UInputAction> brakeAction = nullptr;*/
private:
	UPROPERTY(EditANywhere) bool canSwitchState = true;

	//UI
	//UPROPERTY(EditAnywhere) TSubclassOf<UUserWidget> pauseMenu = nullptr;
	//GPE
	//UPROPERTY(EditAnywhere) TArray<TEnumAsByte<EObjectTypeQuery>> toInteract;

	//State
	UPROPERTY(EditAnywhere) TEnumAsByte<EStateBaihu> currentState = IDLE;
	UPROPERTY(EditAnywhere) TEnumAsByte<EStateBaihu> lastState = NONE;

	UPROPERTY(EditAnywhere) bool inputBust = false;

	UPROPERTY(EditAnywhere)TObjectPtr<UHookComponent> hookComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UDashComponent> dashComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UStompComponent> stompComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UAgilityComponent> agilityComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UPropulsionComponent> propulsionComponent = nullptr;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<UShieldComponent> shieldComponent = nullptr;

private:
	UPROPERTY(EditAnywhere) bool altarMode = false;

	//SpeedLine
	UPROPERTY(EditAnywhere, Category = "FX") FWeightedBlendables _blendables;
	UPROPERTY(EditAnywhere, Category = "FX") TObjectPtr<UMaterialInstanceDynamic> _dynamicMaterial;
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") bool speedLinePostProcessIsActivate = true;
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") bool usePosProcessForSpeedLine = true;
	UPROPERTY(EditAnywhere, Category = "FX|Agility") float currentAgilityValue = 0.0f;
	UPROPERTY(EditAnywhere, Category = "FX|Agility") float speedAgilityValue = 50.0f;
	//UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") bool speedLineNiagaraIsActivate = true;
	//UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") bool useBothSpeedLine = false;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<ULifeComponent> lifeComponent = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<UPlayerMovementComponent> movement = nullptr;

public:
	UFUNCTION(BlueprintCallable) USpringArmComponent* GetSpringArm();

	FOnNewState& OnNewState() { return onNewState; }
	FOnPause& PnPause() { return onPause; }

	FORCEINLINE bool CanSwitchState() {return canSwitchState;}
	FORCEINLINE void SwitchState(bool _bool) { canSwitchState = _bool;}
	//FORCEINLINE TObjectPtr<UCameraComponent> GetCamera() { return camera; }
	FORCEINLINE TEnumAsByte<EStateBaihu> GetCurrentState() { return currentState; }
	FORCEINLINE TEnumAsByte<EStateBaihu> GetLastState() { return lastState; }
	FORCEINLINE TObjectPtr<UCameraPlayerComponent> GetCamera() { return cameraParams; }
	FORCEINLINE TObjectPtr<UHookComponent> GetHookComponent() { return hookComponent; }
	FORCEINLINE TObjectPtr<UDashComponent> GetDashComponent() { return dashComponent; }
	FORCEINLINE TObjectPtr<UStompComponent> GetStompComponent() { return stompComponent; }
	FORCEINLINE TObjectPtr<UPlayerMovementComponent> GetPlayerMovement() { return movement; }
	FORCEINLINE TObjectPtr<UAgilityComponent> GetAgilityComponent() { return agilityComponent; }
	FORCEINLINE TObjectPtr<UPropulsionComponent> GetPropulsionComponent() { return propulsionComponent; }
	FORCEINLINE TObjectPtr<ULifeComponent> GetLifeComponent() { return lifeComponent; }
	FORCEINLINE TObjectPtr<UShieldComponent> GetShieldComponent() { return shieldComponent; }
	FORCEINLINE TObjectPtr<UPostProcessComponent> GetPostProcessComponent() { return postProcessComponent; }
	//FORCEINLINE TObjectPtr<UBoxComponent> GetBodyCollision() { return bodyCollision; }
	FORCEINLINE bool GetAltarMode() { return altarMode; }
	FORCEINLINE void SetAltarMode(const bool& _altarMode) { altarMode = _altarMode; }

public:
	APlayerCharacter(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


public:

	/// <summary>
	/// Update SpeeedLine Intensity in relation to player speed, call UpdateSpeedLineParticule or UpdateSpeedLinePostProcess
	/// </summary>
	void UpdatePostProcess();
	/// <summary>
	/// Update SpeeedLine Intensity Particule version in relation to player speed
	/// </summary>
	//void UpdateSpeedLineParticule();
	/// <summary>
	/// Update SpeeedLine Intensity PostProcess version in relation to player speed
	/// </summary>
	void UpdateSpeedLinePostProcess();
	void UpdateAgilityPostProcess();

	void SetStateOfBaihu(TEnumAsByte<EStateBaihu> _state);
	void SetLastStateOfBaihu(TEnumAsByte<EStateBaihu> _lastState);

	//NEVER CALLED => USELESS METHODS
	//void SetStateOnTick(TEnumAsByte<EStateBaihu> _state);

	void OpenPauseMenu();

	void Interact();

	void IdleState();


	UFUNCTION(BlueprintCallable) void DisablePlayerInput();
	UFUNCTION(BlueprintCallable) void EnablePlayerInput();

	void EndAllAction();
};
