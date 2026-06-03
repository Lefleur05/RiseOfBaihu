// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ToadFlower.generated.h"

UCLASS()
class AToadFlower : public AActor
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollect);
	UPROPERTY(BlueprintAssignable)FOnCollect onCollect;

	UPROPERTY(EditAnywhere, Category = "Settings")TObjectPtr<USoundBase> sound;


	UPROPERTY(EditAnywhere)TObjectPtr<UStaticMeshComponent>body;
	bool isCollect = false;

public:
	FORCEINLINE FOnCollect& OnCollect() { return onCollect; }
	bool isCollected() { return isCollect; }
	
public:	

	// Sets default values for this actor's properties
	AToadFlower();

protected:
	virtual void OnConstruction(const FTransform& Transform)override;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION() void OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
public:	
	// Called every frame
	UFUNCTION(BlueprintCallable)void GetCollected();
	virtual void Tick(float DeltaTime) override;

};
