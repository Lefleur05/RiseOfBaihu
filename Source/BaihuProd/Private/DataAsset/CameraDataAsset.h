// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CameraDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class UCameraDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (ClampMin = "-60.0", ClampMax = "150.0"),
							meta = (ToolTip = "Field of View (FOV) of the Camera , This variable is used to modify the camera's field of view. ")
			 ) float FOV = 90.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "1.0", ClampMax = "10.0"),
						    meta = (ToolTip = "This variable is used to modify the camera's motion blur .") 
			 ) float motionBlurAmount = 1.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "-300.0", ClampMax = "300.0"),
							meta = (ToolTip = "Location of the Camera , Set the -RELATIVE- location of the camera .")
			 ) FVector locationCamera = FVector::Zero();

	UPROPERTY(EditAnywhere, meta = (ClampMin = "-300.0", ClampMax = "300.0"),
							meta = (ToolTip = "Rotation of the Camera , Set the -RELATIVE- rotation of the camera .")
			 ) FRotator rotationCamera = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0.01", ClampMax = "1.0"),
							meta = (ToolTip =  "Obsolete ???")
			 ) float animationSpeed = 0.1f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "1300.0"),
							meta = (ToolTip = "The distance of the springArm , This variable is used to modify the distance who separated the springArm and his target (the player) .") 
			 ) float distanceSpringArm = 300.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "50.0"),
		meta = (ToolTip = "The size of the springArm probe, This variable is used to modify the radius of the collision of the camera in the environnement")
			 ) float probeSize = 40.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "-360", CLampMax = "360"),
							meta = (ToolTip = "allows the X axis (PITCH) to be locked at a certain degree (set a minimum value) . Warning  : Need to be a NEGATIVE value ")
			 ) float ClampMinXAxis = 10.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "-360", CLampMax = "360.0"),
							meta = (ToolTip = "allows the X axis (PITCH) to be locked at a certain degree (set a maximum value)")
			 ) float ClampMaxXAxis = 270.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "-360", CLampMax = "0.0"),
							meta = (ToopTip = "allows the Z axis (YAW) to be locked at a certain degree (set a minimum value). Warning  : Need to be a NEGATIVE value")
			 ) float ClampMinZAxis = 0.0f;

	UPROPERTY(EditAnywhere, meta = (ClampMin = "0.0", CLampMax = "360.0"),
							meta = (ToopTip = "allows the Z axis (YAW) to be locked at a certain degree (set a maximum value)")
			 ) float ClampMaxZAxis = 359.0f;

};
