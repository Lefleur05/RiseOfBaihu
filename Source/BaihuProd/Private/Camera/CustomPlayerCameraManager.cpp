// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/CustomPlayerCameraManager.h"
#include <Utility.h>
#include "Camera/CameraPlayerComponent.h"
#include <Player/PlayerCharacter.h>

void ACustomPlayerCameraManager::ClampRollViewTarget(const float& _minView, const float& _maxView)
{
	if (!camera) return;
	ViewRollMin = _minView;
	ViewRollMax = _maxView;
}

void ACustomPlayerCameraManager::ClampPitchTarget(const float& _minView, const float& _maxView)
{
	if (!camera) return;
	ViewPitchMax = _maxView;
	ViewPitchMin = _minView;
}

void ACustomPlayerCameraManager::ClampPitchViewTarget()
{
	if (!camera) return;
	ViewPitchMax = clampPitchMax + camera->GetPlayerOwner()->GetActorRotation().Pitch;
	ViewPitchMin = (clampPitchMin * 2) + ViewPitchMax;
}

void ACustomPlayerCameraManager::ClampYawViewTarget()
{
	if (!camera) return;
	APlayerCharacter* _player = camera->GetPlayerOwner();
	ViewYawMax = clampYawMax + camera->GetComponentRotation().Yaw;
	ViewYawMin = clampYawMin * 2 + ViewYawMax;
}

void ACustomPlayerCameraManager::ResetViewYaw()
{
	ViewYawMin = 0.0f;
	ViewYawMax = 359.0f;
}

void ACustomPlayerCameraManager::ResetViewPitch()
{
	ViewPitchMin = -90.0;
	ViewPitchMax = 90.0;
}

void ACustomPlayerCameraManager::FocusTarget()
{
	
}

void ACustomPlayerCameraManager::ResetAxes()
{
	ResetViewYaw();
	ResetViewPitch();
}

void ACustomPlayerCameraManager::ClampYawViewTarget( const float _minView, const float _maxView)
{
	if (!camera) return;
	APlayerCharacter* _player = camera->GetPlayerOwner();
	ViewYawMax = _maxView + camera->GetComponentRotation().Yaw;
	ViewYawMin =  (_minView*2) + ViewYawMax;
	FRAME_LOG_CUSTOM("CLAMP ACTIF" , Purple);
}

