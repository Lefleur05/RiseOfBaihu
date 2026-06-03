// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RouteParameters.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FParkourParameters
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float start;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float end;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor color;
	

};
UCLASS()
class URouteParameters : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FParkourParameters> parameters;
	
public:


//#if WITH_EDITOR
//	virtual void PostEditChangeProperty(FPropertyChangedEvent& _PropertyChangedEvent)override;
//
//
//#endif

	UFUNCTION(BlueprintCallable)void MarkDirty();

};
