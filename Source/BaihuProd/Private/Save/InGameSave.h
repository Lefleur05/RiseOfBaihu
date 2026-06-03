#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "InGameSave.generated.h"

UCLASS()
class UInGameSave : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FDateTime lastUpdate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FTimespan timePlayed;

};
