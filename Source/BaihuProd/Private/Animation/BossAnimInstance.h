// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/SpiritAnimInstance.h"
#include "BossAnimInstance.generated.h"

/**
 * 
 */
enum class ESpiritState:uint8;
class ABoss;
UCLASS()
class UBossAnimInstance : public USpiritAnimInstance
{
	GENERATED_BODY()
	

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TArray<TObjectPtr<UAnimSequenceBase>>idleList;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<UAnimSequenceBase>idleToPlay;
	UPROPERTY(BlueprintReadWrite)TObjectPtr<ABoss>bossOwner;
	UPROPERTY(BlueprintReadWrite)float slowDownSpeed;
	UPROPERTY(BlueprintReadWrite)ESpiritState state;
	UPROPERTY(BlueprintReadWrite)bool canBeHit;
	UPROPERTY(BlueprintReadWrite)bool takeBreak;
	UPROPERTY(BlueprintReadWrite)bool onHit;

	
	
public:
	UBossAnimInstance();
protected:

	virtual void NativeBeginPlay()override;
	virtual void NativeUpdateAnimation(float DeltaSeconds)override;
	virtual void InitOwnerAndComponents()override;
	void UpdateMovement(float DeltaSeconds);
	void UpdateBoss();
	UFUNCTION(BlueprintCallable)void RandomIdle();
	UFUNCTION()void OnHit();
	UFUNCTION(BlueprintCallable)void SetSpinningEffect(bool _activate);


};
