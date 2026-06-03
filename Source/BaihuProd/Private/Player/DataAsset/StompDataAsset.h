// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "StompDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UStompDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Stomp", meta = (ToolTip = "The speed of the Stomp")) float stompPower = 150.0f;
	UPROPERTY(EditAnywhere, Category = "Stomp", 
		meta = (ToolTip = "If true, after the Stomp, the character regains the speed they had before the Stomp if the sprint input is triggered when the character touches the ground"))
		bool regainSpeedOnlyInSprint = true;
	UPROPERTY(EditAnywhere, Category = "Stomp",
		meta = (ToolTip = "If this is true, after the Stomp, the character regains the speed they had before the Stomp, no matter what. Please note that if this is true, it replaces the regainSpeedOnlyInSprint variable."))
		bool regainSpeedAllTime = false;
};
