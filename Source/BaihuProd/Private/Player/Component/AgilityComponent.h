// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/DataAsset/AgilityDataAsset.h"
#include "AgilityComponent.generated.h"

class APlayerCharacter;
class UPlayerMovementComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UAgilityComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerMovementComponent> playerMovement = nullptr;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Agility") TObjectPtr<UAgilityDataAsset> dataAsset = nullptr;

	UPROPERTY(EditAnywhere, Category = "Agility", BlueprintReadWrite) bool canAgility = true;
	UPROPERTY(EditAnywhere, Category = "Agility", BlueprintReadWrite) bool inAgility = false;

private:
	UPROPERTY(EditAnywhere, Category = "Agility") float rotateSens = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Agility") float agilityCurrentTimer = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Agility") FRotator startAgilityRotation = FRotator(0.0f);
	UPROPERTY(EditAnywhere, Category = "Agility") FRotator endAgilityRotation = FRotator(0.0f);
	UPROPERTY(EditAnywhere, Category = "Agility") FTimerHandle timerAgility;
	UPROPERTY(EditAnywhere, Category = "Agility") FTimerHandle timerAgilityCoolDown;

	//UPROPERTY(EditAnywhere) TObjectPtr<UDashDataAsset> dataAsset = nullptr;

public:
	FORCEINLINE bool GetInAgility() { return inAgility; };
	FORCEINLINE float GetAgilityTimeRemaning() { return GetWorld()->GetTimerManager().GetTimerRemaining(timerAgility); };
	FORCEINLINE float GetAgilityMaxTime() { if (!dataAsset)return 0.0f; return dataAsset->agilityMaxTime * dataAsset->agilityTimeDilatation; };

public:	
	UAgilityComponent();
protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

private:
	void Init();

public:
	/// <summary>
	/// Function enabling you to start doing Agility, only begin if the character is on the ground
	/// </summary>
	void StartAgility();
	/// <summary>
	///  Function to end Agility
	/// </summary>
	void EndAgility();
	/// <summary>
	/// Function to regain Agility
	/// </summary>
	void EndCoolDownAgility();

	FORCEINLINE bool GetInAgility() const { return inAgility; }
		
};
