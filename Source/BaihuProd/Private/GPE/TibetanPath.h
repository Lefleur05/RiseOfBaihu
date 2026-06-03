// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TibetanMill.h"

#include "TibetanPath.generated.h"

UCLASS()
class ATibetanPath : public AActor
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinish);

	UPROPERTY(EditAnywhere, Category = "Settings")TArray<TSoftObjectPtr<ATibetanMill>>mills;
	UPROPERTY()TSoftObjectPtr<ATibetanMill> currentSoft;
	UPROPERTY(EditAnywhere, Category = "Settings")TObjectPtr<UMaterialInterface> mat;
	UPROPERTY(EditAnywhere, Category = "Settings")float currentSpeedRotation =1;
	UPROPERTY(BlueprintAssignable)FOnFinish onFinish;

	
	int currentIndex=0;
	float currentTime = 0;
	float validTime;
	bool isFinish=false;
	bool isActivate = false;
protected:

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Settings")TSubclassOf<ATibetanMill>toSpawn;
public:
	UFUNCTION(BlueprintCallable) bool IsFinish() { return isFinish; }
	FORCEINLINE FOnFinish& OnFinish() { return onFinish; }

public:	
	// Sets default values for this actor's properties
	ATibetanPath();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();
	virtual void OnConstruction(const FTransform& Transform)override;
	virtual void Destroyed();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/**
	* Changes the mill that can be activated and sets it as the current one
	* Also validates this path.
	* Called when the current mill is activated.
	*/
	UFUNCTION()void UpdateCurrent();
	/**
	* Resets the current mill, validTime, and currentTime.
	* Calls UpdateCurrent afterwards.
	*/
	UFUNCTION()void OnMillActivate(ATibetanMill* _mill);

	/**
	*Create a Mill and automatically in the list
	*/
	UFUNCTION(CallInEditor)void CreateAMill();
	/**
	* Validates all mills in the array, removes invalid or missing entries,
	* and updates the array accordingly.
	*/
	void CheckList();
	void CheckTimer(float DeltaTime);
	/**
	*Reset all data of the path and go back to the first mill current
	*/
	void Reset();
	/**
	* Finishes the Path
	*/
	UFUNCTION(BlueprintCallable)void Finish();

};
