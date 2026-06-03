#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SteamAchievements.h"
#include <Runtime/MoviePlayer/Public/MoviePlayer.h>
#include "CustomGameInstance.generated.h"

UCLASS()
class UCustomGameInstance : public UGameInstance, public FTickableGameObject
{
	GENERATED_BODY()

	FLoadingScreenAttributes loadingScreen;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLoadingStarted);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLoadingEnded);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable) FOnLoadingStarted onLoadingStarted;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable) FOnLoadingEnded onLoadingEnded;

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Tick") void OnGameInstanceTick(float DeltaTime);
	void Init() override;
	void Tick(float DeltaTime) override;
	bool IsTickable() const override;
	bool IsTickableInEditor() const override;
	bool IsTickableWhenPaused() const override;
	TStatId GetStatId() const override;
	UFUNCTION() virtual void BeginLoadingScreen(const FString& _mapName);
	UFUNCTION() virtual void EndLoadingScreen(UWorld* _inLoadedWorld);
};
