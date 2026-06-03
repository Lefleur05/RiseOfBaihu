// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

class ABoss;
class USpiritDetectionComponent;
class UMoveOnSpline;
class AProgressBarWorld;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere) float staminaMax;
	UPROPERTY(EditAnywhere) float currentStamina;
	UPROPERTY(EditAnywhere) float recoveryValue;
	UPROPERTY(EditAnywhere) float spendValue;
	UPROPERTY(EditAnywhere)float scaleProgressBar = 2;
	UPROPERTY(EditAnywhere)TObjectPtr<ABoss> boss;
	UPROPERTY(EditAnywhere)TObjectPtr<USpiritDetectionComponent> detection;
	UPROPERTY(EditAnywhere)TObjectPtr<UMoveOnSpline> move;
	UPROPERTY(EditAnywhere)TSubclassOf<AProgressBarWorld> progressBarClass;
	UPROPERTY()TObjectPtr<AProgressBarWorld> progressBar;

	


	bool isKo = false;

public:
	UFUNCTION(BlueprintCallable) AProgressBarWorld* GetProgressBar() { return progressBar; }

public:	
	// Sets default values for this component's properties
	UStaminaComponent();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason)override;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	void Init();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION() void ResetStamina();
	void SetKo(bool _isKo);
	void Recover(float DeltaTime);
	void WearOut(float DeltaTime);
	void UpdateProgressBar();
};
