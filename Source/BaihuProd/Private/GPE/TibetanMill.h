// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TibetanMill.generated.h"

UCLASS()
class ATibetanMill : public AActor
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FonActivate,ATibetanMill*,_self);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRotate,float,_speed);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStop);

	UPROPERTY(BlueprintAssignable)FonActivate onActivate;
	UPROPERTY(BlueprintAssignable)FOnRotate onRotate;
	UPROPERTY(BlueprintAssignable)FOnStop onStop;
	UPROPERTY(EditAnywhere)TObjectPtr<USkeletalMeshComponent>body;
	UPROPERTY(EditAnywhere)FString boneToRotate;
	UPROPERTY(EditAnywhere, Category = "Settings")TArray<TEnumAsByte<EObjectTypeQuery>>layout;
	UPROPERTY(EditAnywhere, Category = "Settings")float distance = 200;
	UPROPERTY(EditAnywhere, Category = "Settings")float byPassDistance = 100;

	UPROPERTY(EditAnywhere, Category = "Settings")float speedDetect=10;
	UPROPERTY(EditAnywhere, Category = "Settings")float validTime=10;
	UPROPERTY(EditAnywhere, Category = "Settings")float rotateSpeed=500 ;
	UPROPERTY(EditAnywhere, Category = "Settings")TObjectPtr<USoundBase> sound;
	UPROPERTY()TObjectPtr<UMaterialInterface> matOrigin;

	
	UPROPERTY()FTimerHandle detectPlayerTimer;
	UPROPERTY(VisibleAnywhere)bool isActivate=false;
	UPROPERTY(EditAnywhere, Category = "Debug")bool canBeActivate = false;
	UPROPERTY(VisibleAnywhere, Category = "Debug")float currentTimer;

	bool bAvoid = false;
	UPROPERTY()AActor* player;
public:
	FORCEINLINE FonActivate& OnActivate() { return onActivate; }
	FORCEINLINE FOnRotate& OnRotate() { return onRotate; }
	FORCEINLINE FOnStop& OnStop() { return onStop; }
	FORCEINLINE TObjectPtr<UMaterialInterface> GetMatOrign() { return matOrigin; }
	FORCEINLINE TObjectPtr<USkeletalMeshComponent> GetStaticMeshComponent() { return body; }
	FORCEINLINE void SetCanBeActivate(bool _canBeActivate) { canBeActivate= _canBeActivate; }
	FORCEINLINE FTimerHandle GetTimer() { return detectPlayerTimer; }
	FORCEINLINE float GetValidTime() { return validTime; }

public:	
	// Sets default values for this actor's properties
	ATibetanMill();

	virtual void EndPlay(const EEndPlayReason::Type _end)override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform)override;
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/**
	*Checks if the player is nearby and has the required speed
	*/
	void DetectPlayer();

	/**
	* check if is still activate or not
	*/
	void CheckTimer(float DeltaTime);
	/**
	* Rotates based on the player’s speed. 
	*/
	void Vortex(float DeltaTime);
	/**
	* Moves the player relative to this actor using a directional offset.
	*/
	void DodgePLayer(float DeltaTime);
	


};
