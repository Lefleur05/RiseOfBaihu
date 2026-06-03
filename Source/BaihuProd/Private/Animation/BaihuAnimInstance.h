// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BaihuAnimInstance.generated.h"

/**
 * 
 */
class APlayerCharacter;
class UDashComponent;
class ULifeComponent;
class UPlayerMovementComponent;
class UAnimSequence;
class UPropulsionComponent;
class UStompComponent;
UCLASS()
class UBaihuAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
protected:
	UPROPERTY(BlueprintReadWrite)TObjectPtr<APlayerCharacter>player;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UDashComponent>dash;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UStompComponent>stomp;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<ULifeComponent>life;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UPlayerMovementComponent>movement;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UPropulsionComponent>propulsion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)TArray<TObjectPtr<UAnimSequenceBase>>idleList;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<UAnimSequenceBase>idleToPlay;

	UPROPERTY(BlueprintReadWrite) float speed;
	UPROPERTY(BlueprintReadWrite)float freeFallCurrentTime;
	UPROPERTY(BlueprintReadWrite) bool onFly;
	UPROPERTY(BlueprintReadWrite) bool isJumping;
	UPROPERTY(BlueprintReadWrite) bool inSlide;
	UPROPERTY(BlueprintReadWrite) bool useCrouchOrSlide;
	UPROPERTY(BlueprintReadWrite) bool isSprinting;
	UPROPERTY(BlueprintReadWrite) bool inDash;
	UPROPERTY(BlueprintReadWrite) bool isAlive=true;
	UPROPERTY(BlueprintReadWrite) bool isHit;
	UPROPERTY(BlueprintReadWrite) bool isHealing;
	UPROPERTY(BlueprintReadWrite) bool isUseBrake;
	UPROPERTY(BlueprintReadWrite) bool isIdle=true;
	UPROPERTY(BlueprintReadWrite) bool isFreeFall=false;
	UPROPERTY(BlueprintReadWrite) bool isPropulse=false;
	UPROPERTY(BlueprintReadWrite) bool inStomp=false;
	

	UPROPERTY(BlueprintReadWrite)bool canPlayIdle;
	UPROPERTY(BlueprintReadWrite)float idleTimer;
	UPROPERTY(BlueprintReadWrite)float idleRandomDelay;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)float freeFallTime;

private:
	UBaihuAnimInstance();


protected:
	virtual void NativeBeginPlay()override;
	virtual void NativeUpdateAnimation(float DeltaSeconds)override;
	void InitOwnerAndComponents();
	void UpdateMovementValue(float DeltaSeconds);
	void UpdateIdle(float DeltaSeconds);
	void UpdateDashValue();
	void UpdateStomp();

public:
	UFUNCTION() void OnJump();
	UFUNCTION() void OnSprint();
	UFUNCTION() void OnHit();
	UFUNCTION() void OnHealing();
	UFUNCTION() void OnDeath();
	UFUNCTION() void OnRespawn();
	UFUNCTION() void OnEndSprint();
	UFUNCTION() void OnStartCrouch();
	UFUNCTION() void OnEndCrouch();
	UFUNCTION() void OnPropulse();


	
};
