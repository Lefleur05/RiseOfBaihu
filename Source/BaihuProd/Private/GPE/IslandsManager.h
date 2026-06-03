// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlyingIslands.h"
#include "Nodes/BaseNode.h"

#include "CrystalsCluster.h"
#include "IslandsManager.generated.h"

UCLASS()
class AIslandsManager : public AActor
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

	UPROPERTY(EditAnywhere)TArray<TSoftObjectPtr<AFlyingIslands>>islands;
	UPROPERTY(EditAnywhere)TSoftObjectPtr<ACrystalsCluster>crystal;
	
	bool isFinish = false;

	

public:
	UFUNCTION(BlueprintCallable) bool IsFinish() { return isFinish; }

	FORCEINLINE void SetCrystal(TSoftObjectPtr<ACrystalsCluster>_crystal) { crystal = _crystal; }
public:	
	// Sets default values for this actor's properties
	AIslandsManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	/**
	*Add a island in the Array
	*/
	void Add(AFlyingIslands* _islands);
	/**
	*Check if all islands in the array have arrived at the destination. 
	*/
	UFUNCTION()void CheckAllIslands();
	/**
	* Rebinds event of islands
	*/
	void Rebind(AFlyingIslands* _islands);
	UFUNCTION(CallInEditor)void CheckList();
	UFUNCTION(BlueprintCallable) void SaveAllFinish();


};
