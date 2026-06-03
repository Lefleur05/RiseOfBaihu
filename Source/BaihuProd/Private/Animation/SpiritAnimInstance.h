// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SpiritAnimInstance.generated.h"

/**
 * 
 */
class UMoveOnSpline;
class UMaskAttack;
class ASpirit;
UCLASS()
class USpiritAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected :
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UMoveOnSpline>movement;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<UMaskAttack>attack;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<ASpirit>owner;

	UPROPERTY(BlueprintReadWrite)bool isFlying;
	UPROPERTY(BlueprintReadWrite)bool isAttack;
	UPROPERTY(BlueprintReadWrite)bool isDead=false;

public:
	USpiritAnimInstance();
protected:

	virtual void NativeBeginPlay()override;
	virtual void NativeUpdateAnimation(float DeltaSeconds)override;
	virtual void InitOwnerAndComponents();

	UFUNCTION()void OnAttack();
	UFUNCTION()void OnDeath();
};
