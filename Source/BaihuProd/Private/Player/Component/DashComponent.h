// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include <GameFramework/CharacterMovementComponent.h>
#include "Player/DataAsset/DashDataAsset.h"
#include "Components/BoxComponent.h"
#include "DashComponent.generated.h"

class APlayerCharacter;
class UPlayerMovementComponent;
class UHookComponent;

class UNiagaraSystem;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UDashComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	//UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> body = nullptr;
	//UPROPERTY(VisibleAnywhere) TObjectPtr<UCharacterMovementComponent> charMoveComp = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerMovementComponent> playerMovement = nullptr;
	UPROPERTY()TObjectPtr<UHookComponent> hookComponent = nullptr;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UDashDataAsset> dataAsset = nullptr;

	UPROPERTY(EditAnywhere, Category = "Dash", BlueprintReadWrite) bool canDash = true;
	UPROPERTY(EditAnywhere, Category = "Dash", BlueprintReadWrite) bool inDash = false;

private:
	UPROPERTY(EditAnywhere, Category = "Dash") float currentDashDistance = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Dash") float gravityScale = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Dash| Hold") bool isBlocked = false;
	UPROPERTY(EditAnywhere, Category = "Dash| Hold") FVector initalDashTargetLoc = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash| Hold") float currentTimeHold = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Dash") float currentDashTime = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Dash") FVector currentDashTargetLoc = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash") FVector startDashVelocity = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Dash") FVector startLocation = FVector(0.0f);

	UPROPERTY(EditAnywhere, Category = "Dash") FTimerHandle dash;
	UPROPERTY(EditAnywhere, Category = "Dash") FTimerHandle dashCoolDown;

	UPROPERTY(Editanywhere, Category = "Dash| FX") TObjectPtr<UNiagaraSystem> dashFX = nullptr;
	UPROPERTY(Editanywhere, Category = "Dash| FX") TObjectPtr<UNiagaraSystem> dashRecoverFX = nullptr;
	UPROPERTY(Editanywhere, Category = "Dash| FX") bool waitGroundForRecoverFX = false;

public:
	FORCEINLINE bool GetInDash() { return inDash; }

public:	
	UDashComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

private:

	void Init();
	/// <summary>
	/// Function for update Dash, move character and add distance to the dash with the hold
	/// </summary>
	void Dash();
	/// <summary>
	///  Function to end Dash
	/// </summary>
	void EndDash();
	bool BoxTrace(FHitResult& _result, FVector _start, FVector _end, bool _perssitantDebug = false);

	void DashFX();
	void DashRecoverFX();

public:
	/// <summary>
	///  Function enabling you to start doing Dash
	/// </summary>
	void StartDash();
	/// <summary>
	/// Function to regain Dash after a cooldown, and if the character is on the ground
	/// </summary>
	void EndDashCoolDown();
	UFUNCTION() void DesactivateDash();
	UFUNCTION() void ActivateDash();
	UFUNCTION() void ActivateAndRefillDash();
	UFUNCTION() void ResetTimerDash();
	/// <summary>
	/// Fonction force to regain the dash, without condition
	/// </summary>
	/// <param name="_resetCooldown"></param>
	void ForceRefillDash(const bool& _resetCooldown = false);
};
