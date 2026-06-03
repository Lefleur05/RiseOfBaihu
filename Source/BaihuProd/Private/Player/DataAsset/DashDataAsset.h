// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DashDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UDashDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Debug",
		meta = (ToolTip = "It draws two debugging lines, the green line corresponds to the initial Dash and the red line corresponds to the Dash with the hold option."))
		bool showDebugDash = false;

	UPROPERTY(EditAnywhere, Category = "Dash", meta = (ToolTip = "If true use the time for dash, if false use a speed")) bool useDashTime = false;
	UPROPERTY(EditAnywhere, Category = "Dash", meta = (ToolTip = "If True, the Dash follows the angle of the character.")) bool followMeshVerticalRotation = true;
	UPROPERTY(EditAnywhere, Category = "Dash", meta = (ToolTip = "Speed of the Dash")) float dashSpeed = 10.0f;
	UPROPERTY(EditAnywhere, Category = "Dash", meta = (ToolTip = "Minimum distance to finish the Dash")) float minDistanceForEndDash = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Dash", BlueprintReadWrite, meta = (ToolTip = "CoolDown for use Dash again, in Second (start at the end of the Dash)")) float dashCoolDownTime = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Dash", meta = (ToolTip = "Used only if useDashTime is true, corresponds to Dash Time")) float dashTime = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Dash", 
		meta = (ToolTip = "Curve representing the distance travelled by the Dash (the higher the current speed, the greater the distance travelled by the Dash)"))
		TObjectPtr<UCurveFloat> dashDistanceOnSpeedCurve = nullptr;
	UPROPERTY(EditAnywhere, Category = "Dash", 
		meta = (ToolTip = "Type of collision between objects that can prevent players from performing a Dash"))
		TArray<TEnumAsByte<EObjectTypeQuery>> dashLayer;

	UPROPERTY(EditAnywhere, Category = "Dash| Hold", meta = (ToolTip = "If this is true, we can hold down the Dash key to increase the distance travelled")) bool useHoldDash = true;
	UPROPERTY(EditAnywhere, Category = "Dash| Hold", meta = (ToolTip = "Maximum distance Add to the initial distance of the Dash")) float maxHoldDashDistance = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Dash| Hold", meta = (ToolTip = "Maximum time to maintain to achieve maximum distance")) float maxTimeHold = 0.2f;

};
