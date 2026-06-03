// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GravityTree.generated.h"

UCLASS()
class AGravityTree : public AActor
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)TObjectPtr<UStaticMeshComponent>body = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings")TArray<TEnumAsByte<EObjectTypeQuery>>layout;
	UPROPERTY(EditAnywhere, Category = "Settings")bool activate = false;
	UPROPERTY()FTimerHandle timer;

	UPROPERTY(EditAnywhere)float gravityForce = 5;

public:
	FORCEINLINE float GetGravityForce() { return gravityForce; }
	void SetActivate(bool _activate);
public:	
	// Sets default values for this actor's properties
	AGravityTree();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/**
	* Searches for the player nearby and changes gravity
	*/
	void StartAttract();

};
