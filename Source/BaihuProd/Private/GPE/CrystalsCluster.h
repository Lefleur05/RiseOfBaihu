// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IA/InteractableInterface.h"
#include "GravityTree.h"

#include "CrystalsCluster.generated.h"

UCLASS()
class ACrystalsCluster : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)TObjectPtr<UStaticMeshComponent>body = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings")TObjectPtr<AGravityTree>tree = nullptr;
	
	//UPROPERTY(EditAnywhere)float distanceToTrigger;

	bool canBeTrigger = false;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool activate = false;

	//UPROPERTY(EditAnywhere,BlueprintReadWrite)TArray<TEnumAsByte<EObjectTypeQuery> > layout;
	
public:
	/**
	* Enables collision, visibility, and interaction
	*/
	void SetActivate(bool _activate);
public:	
	// Sets default values for this actor's properties
	ACrystalsCluster();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();
	//void InitInput();
	virtual void OnConstruction(const FTransform& Transform)override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/**
	* Enable the tree’s gravity
	*/
	void Interact_Implementation()override;

};
