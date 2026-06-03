// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/DataAsset/PlayerMovementDataAsset.h"
#include "Player/DataAsset/PropulsionDataAsset.h"
#include "InputActionValue.h"
#include "PropulsionComponent.generated.h"

class APlayerCharacter;
class UPlayerMovementComponent;

class UNiagaraSystem;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UPropulsionComponent : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPropulse);
	UPROPERTY(BlueprintAssignable)FOnPropulse onPropulse;

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerMovementComponent> playerMovement = nullptr;

	UPROPERTY(EditAnywhere) TObjectPtr<UPropulsionDataAsset> dataAsset = nullptr;
	UPROPERTY() FTimerHandle propulseDelayTimer;
	UPROPERTY(EditAnywhere) float propulseDelay=0.6f;

	UPROPERTY(EditAnywhere, Category = "Propulsion") bool canPropulse = true;
	UPROPERTY(EditAnywhere, Category = "Propulsion") bool inPropulse = false;
	UPROPERTY(EditAnywhere, Category = "Propulsion") float curveTime = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Propulsion") float zOffset = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Propulsion") float currentDistance = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Propulsion") FVector propulsionStartForward = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Propulsion") FVector propulsionOnAirStart = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Propulsion") FTimerHandle timerPropulsion;

	UPROPERTY(Editanywhere, Category = "Propulsion| FX") TObjectPtr<UNiagaraSystem> propulsionFX = nullptr;

public:
	FORCEINLINE bool GetInPropulse()const { return inPropulse; }
	FORCEINLINE bool GetKeepInertia()const { if (dataAsset)return dataAsset->keepInertia; return false; }
	FORCEINLINE FOnPropulse& GetOnPropulse() { return onPropulse; }

public:	
	// Sets default values for this component's properties
	UPropulsionComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

private:
	void Init();

public:
	/// <summary>
	/// Function enabling you to start doing Propulsion, only begin if the character is on the ground
	/// </summary>
	void StartPropulse();

	/// <summary>
	/// unction for update Propulsion, move character with spline in the dataAsset
	/// </summary>
	void Propulsion();

	/// <summary>
	/// Function to end Propulsion
	/// </summary>
	void EndPropulsion();

	/// <summary>
	/// This function is called during Propulsion to replace the character's basic movement with the movements during Propulsion 
	/// </summary>
	/// <param name="_value"></param>
	void MovementPropulsion(const FInputActionValue& _value);

	void FXPropulsion();
		
};
