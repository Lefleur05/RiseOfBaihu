// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TibetanPath.h"
#include "Nodes/BaseNode.h"
#include "TibetanManager.generated.h"

UCLASS()
class ATibetanManager : public AActor
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings")TArray<TSoftObjectPtr<ATibetanPath>>paths;
	bool allIsFinish = false;
public:
	UFUNCTION(BlueprintCallable)bool GetAllIsFinish() { return allIsFinish; }
public:	
	// Sets default values for this actor's properties
	ATibetanManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();

public:	
	// Called every frame
	/**
	*Add a paths in the Array
	*/
	void Add(ATibetanPath* _path);
	/**
	* Checks if all paths in the array have finished
	*/
	UFUNCTION()void CheckAllFinish();
	/**
	* Rebinds event of paths
	*/
	void Rebind(ATibetanPath* _path);
	/**
	*Validates all paths in the array, removes invalid or missing entries,
	* and updates the array accordingly.
	*/
	void CheckList();

	UFUNCTION(BlueprintCallable) void SaveAllFinish();


};
