#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrackingEffect.h"
#include "Spirit.h"
#include "InteractableInterface.h"
#include "SpiritDen.generated.h"

UCLASS()
class ASpiritDen : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractChange);
	UPROPERTY(BlueprintAssignable)FOnInteractChange onInteractChange;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSpiritCapture);
	UPROPERTY(BlueprintAssignable)FOnSpiritCapture onSpiritCapture;
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	
	UPROPERTY(EditAnywhere) TSubclassOf<ATrackingEffect> trackingEffect = nullptr;
	UPROPERTY(EditAnywhere) FVector spawnOffset = FVector(100, 0, 100);
	UPROPERTY(EditAnywhere) TObjectPtr<ASpirit> spiritRef = nullptr;

	UPROPERTY() TObjectPtr<ATrackingEffect> currentEffect = nullptr;

	UPROPERTY(EditAnywhere) bool spiritIsCapture = false;
public:
	FORCEINLINE bool GetSpiritIsCapture() { return spiritIsCapture; }
	FORCEINLINE UFUNCTION(BlueprintCallable) FOnInteractChange& GetOnInteractChange() { return onInteractChange; }
	FORCEINLINE UFUNCTION(BlueprintCallable) FOnSpiritCapture& GetOnSpiritCapture() { return onSpiritCapture; }
public:	
	ASpiritDen();

protected:
	virtual void BeginPlay() override;
	void Init();
	/**
	*Delete the currentEffect
	*/
	void RemoveCurrentEffect();
	/**
	* Deactivates the spirit den when it is captured
	*/
	UFUNCTION() void OnSpiritCapture();
public:
	void Interact_Implementation() override;
};
