// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AgilityDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UAgilityDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Settings|Agility", BlueprintReadWrite, meta = (ToolTip = "Cooldown of the Agility")) float agilityCoolDown = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility", BlueprintReadWrite, meta = (ToolTip = "Max duration of Agility")) float agilityMaxTime = 2.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility", meta = (ToolTip = "Value that multiplies the time during Agility")) float agilityTimeDilatation = 0.3f;
	//UPROPERTY(EditAnywhere, Category = "Settings|Agility") float agilityAngle = 90.0f;
	//UPROPERTY(EditAnywhere, Category = "Settings|Agility") float agilitySpeed = 5.0f;// divide by 100.0f
};
