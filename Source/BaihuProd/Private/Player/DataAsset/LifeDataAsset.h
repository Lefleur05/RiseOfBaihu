// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LifeDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class ULifeDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Life", meta = (ToolTip = "")) float delayOfInvulnerability = 2.5f;
	UPROPERTY(EditAnywhere, Category = "Life", meta = (ToolTip = "")) TArray<float> lifeMaterialValue = TArray<float>();
	UPROPERTY(EditAnywhere, Category = "Life", meta = (ToolTip = "Delay Before Respawn, in Second"))  float timeRespawn = 10.0f;


};
