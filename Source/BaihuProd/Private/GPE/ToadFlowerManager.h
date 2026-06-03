// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"

#include "ToadFlowerManager.generated.h"

class AToadFlower;
UCLASS()
class AToadFlowerManager : public AActor
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)TArray<TSoftObjectPtr<AToadFlower>>flowers;
	bool isFinish = false;
public:
	UFUNCTION(BlueprintCallable) bool IsFinish() { return isFinish; }


	
public:	
	// Sets default values for this actor's properties
	AToadFlowerManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	void Add(AToadFlower* _flower);
	
	UFUNCTION()void CheckAllFinish();
	
	void Rebind(AToadFlower* _flower);

	void StartQuest();
	void HideAllFlower();
	UFUNCTION(CallInEditor)void CheckList();

	UFUNCTION(BlueprintCallable) void SaveAllFinish();
};
