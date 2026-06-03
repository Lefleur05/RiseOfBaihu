// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lantern.generated.h"

class USphereComponent;
class ALightHuntManager;

UCLASS()
class ALantern : public AActor
{
	GENERATED_BODY()

protected:
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnActiveNS);
    UPROPERTY(BlueprintAssignable, BlueprintType) FOnActiveNS onActiveNS;
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStopNS);
    UPROPERTY(BlueprintAssignable, BlueprintType) FOnStopNS onStopNS;

private:
    UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent>triggerZone;
    UPROPERTY(EditAnywhere, Category = "Settings") float activationSpeed = 600.0f;
    bool isActivated = false;
    TObjectPtr<ALightHuntManager> managerRef;

public:
    FORCEINLINE FOnActiveNS& OnActiveNS() { return onActiveNS; }
    FORCEINLINE FOnStopNS& OnStopNS() { return onStopNS; }
    FORCEINLINE void SetManagerRef(ALightHuntManager* _manager) { managerRef = _manager; }
	
public:	
	ALantern();

protected:
    UFUNCTION() void OnPlayerEnter(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
    void ResetGPE();
    void SetGPEActive();

};
