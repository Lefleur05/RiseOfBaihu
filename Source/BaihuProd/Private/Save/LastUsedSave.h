// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "LastUsedSave.generated.h"

/**
 * 
 */
UCLASS()
class ULastUsedSave : public USaveGame
{
	GENERATED_BODY()
	

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString saveFolder = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString saveFile = "";
};
