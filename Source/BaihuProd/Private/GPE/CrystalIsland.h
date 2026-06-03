// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "CrystalIsland.generated.h"

UCLASS()
class ACrystalIsland : public AActor
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")TObjectPtr<USceneComponent>direction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")TObjectPtr<UStaticMeshComponent>body = nullptr;
private:
	UPROPERTY(EditAnywhere, Category = "Settings")TArray<TEnumAsByte<EObjectTypeQuery>>layout;
	UPROPERTY(EditAnywhere, Category = "Settings")TObjectPtr<UNiagaraComponent>ray=nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings")FColor color;
	UPROPERTY(EditAnywhere, Category = "Settings")FColor endColor;
	UPROPERTY(EditAnywhere, Category = "Settings")float range;
	UPROPERTY(EditAnywhere, Category = "Settings")float intensity;
	UPROPERTY(EditAnywhere, Category = "Settings")bool changeColorOnDestination;
	FTimerHandle timer;
	

	
public:	
	// Sets default values for this actor's properties
	ACrystalIsland();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Init();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/**
	* Check the distance of the ray FX
	*/
	void CheckObstacles();
	/**
	* Called when the island parent has arrived at the destination
	*/
	UFUNCTION()void OnDestination();

};
