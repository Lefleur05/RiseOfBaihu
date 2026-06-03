// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SaveGameList.generated.h"

/**
 * 
 */
UCLASS()
class USaveGameList : public USaveGame
{
	GENERATED_BODY()
	

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FString> listOfSaves = TArray<FString>();
};
