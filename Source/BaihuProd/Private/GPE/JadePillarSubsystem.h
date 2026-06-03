#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "JadePillarSubsystem.generated.h"

UCLASS()
class UJadePillarSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int seconds = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int milliseconds = 0;

public:
	FORCEINLINE void SetSeconds(const int& _seconds) { seconds = _seconds; }
	FORCEINLINE void SetMilliseconds(const int& _milliseconds) { milliseconds = _milliseconds; }
};
