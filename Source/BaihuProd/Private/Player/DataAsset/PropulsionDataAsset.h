// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PropulsionDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UPropulsionDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "If true, in order to propulse the player, he must be stationary.")) bool needToBeStopped = true;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "If true, the player can rotate during the Propulsion.")) bool canRotateInPropulsion = true;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "If true, rotation changes propulsion movement. Please note that the curveDistancePropulsion will no longer be used")) bool rotationCanChangeJump = true;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "If true, at the end of the propulsion, the player's speed before propulsion is restored.")) bool keepInertia = false;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "The speed at which the player can turn during Propulsion.")) float propulsionRotationSpeed = 50.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Scale of The Propulsion")) float propulsionPower = 650.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Total distance to be covered during propulsion")) float distancePropulsion = 1000.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Propulsion trajectory")) TObjectPtr<UCurveFloat> curveJumpPropulsion = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Distance curve")) TObjectPtr<UCurveFloat> curveDistancePropulsion = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Box size ensuring that no objects can prevent players from Propulsion")) FVector boxCheckPropulsion = FVector(10.0f);
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion",
		meta = (ToolTip = "Type of collision between objects that can prevent players from propelling themselves forward."))
	TArray<TEnumAsByte<EObjectTypeQuery>> objectCanBlockPropulseLayer;
};
