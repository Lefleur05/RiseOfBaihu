// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HealingLantern.generated.h"

class APlayerCharacter;

class UNiagaraSystem;
class UNiagaraComponent;

UCLASS()
class AHealingLantern : public AActor
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;

	UPROPERTY(EditAnywhere) bool showDebugRange = false;

	UPROPERTY(EditAnywhere) bool fullHeal = true;

	UPROPERTY(EditAnywhere) float healRange = 250.0f;
	UPROPERTY(EditAnywhere) FTimerHandle healingTimer;

	UPROPERTY(EditAnywhere) float healCountPV = 1.0f;
	UPROPERTY(EditAnywhere) float currentTimeHealing = 0.0f;

	UPROPERTY(Editanywhere, Category = "FX") bool useFX = true;
	UPROPERTY(Editanywhere, Category = "FX") bool waitFXEnd = false;
	UPROPERTY(Editanywhere, Category = "FX") TObjectPtr<UNiagaraSystem> healingFX = nullptr;
	UPROPERTY(Editanywhere, Category = "FX") TObjectPtr<UNiagaraComponent> currentFX = nullptr;
	UPROPERTY(Editanywhere, Category = "FX") float timeGoToTarget = 1.0f;
	UPROPERTY(Editanywhere, Category = "FX") float currentTimeGoToTarget = 0.0f;
	
public:	
	AHealingLantern();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);


	void Init();
	bool InRange();
	void HealPlayer();
	void Heal();
	void DebugRange();

	void SpawnHealingFX();
	void UpdateHealingFX();

};
