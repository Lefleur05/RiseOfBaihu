// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlyingIslands.generated.h"

UCLASS()
class AFlyingIslands : public AActor
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDestination);
	UPROPERTY(BlueprintAssignable)FOnDestination onDestination;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Settings")TObjectPtr<UStaticMeshComponent>body = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")TObjectPtr<USceneComponent>destination = nullptr;

private:
	UPROPERTY(EditAnywhere, Category = "Settings")float speed = 50;
	UPROPERTY(EditAnywhere, Category = "Settings")float heightDiff = 200
		;
	bool isHit = false;
public:
	FORCEINLINE FOnDestination& OnDestination() {return onDestination;}
	UFUNCTION(BlueprintCallable) bool IsHit() {return isHit;}
public:	
	// Sets default values for this actor's properties
	AFlyingIslands();
	virtual void OnConstruction(const FTransform& Transform)override;
protected:
	// Called when the game starts or when spawned

	virtual void BeginPlay() override;
	void Init();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION() void OnHit(UPrimitiveComponent* _hitComponent, AActor* _other, UPrimitiveComponent* _otherComponent, FVector _normalImpulse, const FHitResult& _hit);
	/**
	*Move the body to the destination
	* already Call in Tick
	*/
	void MoveToDestination(float DeltaTime);
	/**
	*Swap the position of the body and the destination
	*/
	UFUNCTION(CallInEditor)void SwapPosition();
	UFUNCTION(CallInEditor)void DrawHitValide();

	UFUNCTION(BlueprintCallable)void SaveIsFinish();
};
