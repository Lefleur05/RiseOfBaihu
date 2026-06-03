// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystemInterface.h"
#include "TimeStopNode.generated.h"

UCLASS()
class ATimeStopNode : public ABaseNode
{
	GENERATED_BODY()


	UPROPERTY(EditAnywhere, Category = "Settings") float timeDilationFrom = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Settings") float timeDilationTo = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Settings") float timeDilationIncrementValue = 0.01f;

	/*UPROPERTY(EditAnywhere, Category = "Settings") FKey resumeKeyboardKey;
	UPROPERTY(EditAnywhere, Category = "Settings") FKey resumeGamepadKey;*/
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<UInputAction> resumeAction;
	UPROPERTY(EditAnywhere, Category = "Settings") TArray<TObjectPtr<ABaseNode>> nodesToTriggerWhenTimeStop;

	UPROPERTY() TObjectPtr<APlayerController> cachedPlayerController = nullptr;
	float currentDilation = 0.0f;
	bool waitingForResume = false;
	bool hasBeenTrigger = false;
	IEnhancedInputSubsystemInterface* inputInterface;
	TArray<FKey> outKeys;


public:
	ATimeStopNode();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Trigger() override;

protected:
	void StopTime();
	void ResumeTime();
	
};
