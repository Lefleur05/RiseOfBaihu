// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerDataAsset.generated.h"

/**
 * 
 */
class UInputMappingContext;
class UInputAction;

UCLASS()
class UPlayerDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	//Input
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputMappingContext> mapping = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> moveAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> jumpAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> lookAction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input") TObjectPtr<UInputAction> XlookAction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input") TObjectPtr<UInputAction> YlookAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> sprintAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> crouchSlideAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> pauseAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> interactAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> stompAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> inventoryAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> agilityAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> dashAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> hookAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> brakeAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> resetCameraAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> propulsionAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> focusAction = nullptr;
	UPROPERTY(EditAnywhere, Category = "Input") TObjectPtr<UInputAction> shieldAction = nullptr;

	//UI
	UPROPERTY(EditAnywhere, Category = "UI") TSubclassOf<UUserWidget> pauseMenu = nullptr;

	//GPE
	UPROPERTY(EditAnywhere, Category = "GPE") TArray<TEnumAsByte<EObjectTypeQuery>> toInteract;

	//FX SpeedLine
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") float minSpeedDisplaySpeedLine = 600.0f;
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FName maxScaleNameVariable = "MaxScaleLine";
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FName minScaleNameVariable = "MinScaleLine";
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FName velocityNameVariable = "CurrentVelocity";
	//UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FString maxScaleNameVariable = "MaxScaleLine";
	//UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FString minScaleNameVariable = "MinScaleLine";
	//UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FString velocityNameVariable = "CurrentVelocity";
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FVector2D maxSpeedLineScale = FVector2D(0.1f, 20.0f);
	UPROPERTY(EditAnywhere, Category = "FX|SpeedLine") FVector2D minSpeedLineScale = FVector2D(0.05, 10.0f);
	
};
