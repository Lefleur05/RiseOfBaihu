// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "LightHuntManager.generated.h"

class USplineComponent;
class ALantern;

UCLASS()
class ALightHuntManager : public AActor
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollected);

	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnCollected onCollected;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USplineComponent> spline;
	UPROPERTY(EditAnywhere, Category = "Settings") TSubclassOf<ALantern> gpeClass;
	UPROPERTY(EditAnywhere, Category = "Settings") float spacing = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "1.0")) float globalTimeLimit = 10.0f;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when interacting with the confucius retreat"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

	UPROPERTY(VisibleAnywhere,Category = "Debugs") TArray<TObjectPtr<ALantern>> gpeList;
	int activeCount = 0;
	bool timerStarted = false;
	FTimerHandle globalTimerHandle;
	
public:	
	ALightHuntManager();

protected:
	virtual void BeginPlay() override;
	void SpawnGPEsAlongSpline();
	UFUNCTION() void OnTimerExpired();

public:
	void OnGPEActivated(ALantern* _lantern);
	void Win();
	void ResetAllLanterns();
	UFUNCTION(BlueprintCallable) void WinFromBP();

};
