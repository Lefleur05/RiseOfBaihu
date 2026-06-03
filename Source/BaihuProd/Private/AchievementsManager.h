#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SteamAchievements.h"
#include "AchievementsManager.generated.h"

USTRUCT(BlueprintType)
struct FAchievementConstruct
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) int achievementID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString apiName;
};

USTRUCT(BlueprintType)
struct FStatConstruct
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) int statID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString apiName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool isFloat;
};


UCLASS()
class UAchievementsManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void SetupAchievements(TArray<FAchievementConstruct> _achievements, TArray<FStatConstruct> _stats);
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void StartSteam();
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void StopSteam();
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void RunSteamCallbacks();
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void LockAchievement(FString _achievementId);
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void UnlockAchievement(FString _achievementId);
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static void SetAchievementProgress(FString _statID, FString _achievementId, float _currentProgress, float _maxProgress, bool _showProgress = true);
	UFUNCTION(BlueprintCallable, Category = "Steam Achievements") static float GetStat(FString _statId);
};
