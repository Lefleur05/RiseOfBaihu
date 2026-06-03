// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "CameraPlayerComponent.h"
#include "CustomPlayerCameraManager.generated.h"

/**
 * 
 */
class UCameraPlayerComponent;
UCLASS()
class ACustomPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	

	UPROPERTY(EditAnywhere) TObjectPtr<UCameraPlayerComponent> camera;
	UPROPERTY(EditAnywhere) float clampYawMin = -20.0f;
	UPROPERTY(EditAnywhere) float clampYawMax =  20.0f;

	UPROPERTY(EditAnywhere) float clampPitchMin = -20.0f;
	UPROPERTY(EditAnywhere) float clampPitchMax = -20.0f;


	//virtual void BeginPlay() override;
public:
	FORCEINLINE void SetCamera(TObjectPtr<UCameraPlayerComponent> _newCam) { camera = _newCam; };
public:
	void ClampYawViewTarget(const float _minView, const float _maxView);
	void ClampYawViewTarget();

	void ClampRollViewTarget(const float& _minView, const float& _maxView);
	void ClampPitchTarget(const float& _minView, const float& _maxView);
	void ClampPitchViewTarget();

	void ResetViewYaw();
	void ResetViewPitch();

	void FocusTarget();
	void ResetAxes();
};
