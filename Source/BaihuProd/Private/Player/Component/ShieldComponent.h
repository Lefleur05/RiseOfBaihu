// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShieldComponent.generated.h"

class APlayerCharacter;
class UNiagaraSystem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UShieldComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShieldBlock);
protected:
	UPROPERTY(EditAnywhere, BlueprintAssignable, Category = "Event") FOnShieldBlock onShieldBlock;

private:
	UPROPERTY(EditAnywhere) bool canShield = true;
	UPROPERTY(EditAnywhere) bool inShield = false;
	UPROPERTY(EditAnywhere) float shieldCurrentTime = 0.0f;
	UPROPERTY(EditAnywhere) float shieldTimeDuration = 0.5f;
	UPROPERTY(EditAnywhere) float shieldTimeCooldown = 1.0f;
	UPROPERTY(EditAnywhere) float shieldRadius = 100.0f;
	UPROPERTY(EditAnywhere) TArray<TEnumAsByte<EObjectTypeQuery>> shieldLayer;
	UPROPERTY(EditAnywhere) FTimerHandle shieldTimer;
	UPROPERTY(EditAnywhere) FTimerHandle shieldCooldownTimer;

	UPROPERTY(Editanywhere, Category = "FX") TObjectPtr<UNiagaraSystem> shieldFX = nullptr;
	UPROPERTY(Editanywhere, Category = "FX") TObjectPtr<UNiagaraSystem> shieldImpactFX = nullptr;


public:
	FORCEINLINE bool GetInShield() { return inShield; }
	FORCEINLINE FOnShieldBlock& GetOnShieldBlock() { return onShieldBlock; }
public:	
	// Sets default values for this component's properties
	UShieldComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	void Init();
	/// <summary>
	/// This function checks whether a projectile or enemy is within a certain range. If so, or if the time limit has expired, it calls the EndShield function.
	/// </summary>
	void UpdateShield();
	/// <summary>
	/// This function ends the shield, sets the CanShield boolean to false, and calls the EndCooldownShield function.
	/// </summary>
	void EndShield();
	/// <summary>
	///  This function resets the shield.
	/// </summary>
	void EndCooldownShield();

public:
	/// <summary>
	/// This function launches the Timer_Loop shieldTimer, which calls the UpdateShield() function.
	/// </summary>
	void StartShield();

	void ShieldFX();
	void ImpactShieldFX(FHitResult _result);
	void ImpactShieldFX(const FVector& _impactPoint);
		
};
