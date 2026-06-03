// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include <GameFramework/CharacterMovementComponent.h>
#include "Component/PlayerMovementComponent.h"
#include "Player/DataAsset/StompDataAsset.h"
#include "StompComponent.generated.h"

class APlayerCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UStompComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<UCharacterMovementComponent> charMoveComp = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerMovementComponent> playerMovement = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UStompDataAsset> dataAsset = nullptr;

	UPROPERTY(EditAnywhere, Category = "Stomp") bool canStomp = true;
	UPROPERTY(EditAnywhere, Category = "Stomp") bool inStomp = false;
	UPROPERTY(EditAnywhere, Category = "Stomp") FVector lastVelocityForStomp = FVector(0.0f);

public:
	FORCEINLINE bool GetInStomp() { return inStomp; }
	FORCEINLINE void SetInStomp(bool _inStomp) { inStomp = _inStomp; }

public:	
	// Sets default values for this component's properties
	UStompComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Init();

public:	
	/// <summary>
	/// Function enabling you to start doing Stomp
	/// </summary>
	void StartStomp();
		
private:
	/// <summary>
	/// Function for update Stomp, move character if not on the ground
	/// </summary>
	void UpdateStomp();
};
