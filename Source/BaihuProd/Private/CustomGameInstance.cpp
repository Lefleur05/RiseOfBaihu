#include "CustomGameInstance.h"
#include "utility.h"
#include "Framework/Application/NavigationConfig.h"

void UCustomGameInstance::Init()
{
	Super::Init();
	LOG("GameInstance Init!");
	TSharedRef<FNavigationConfig> _navigationConfig = MakeShared<FNavigationConfig>();
	_navigationConfig->bTabNavigation = false;
	_navigationConfig->bKeyNavigation = false;
	_navigationConfig->bAnalogNavigation = false;
	FSlateApplication::Get().SetNavigationConfig(_navigationConfig);
	//FCoreUObjectDelegates::PreLoadMap.AddUObject(this, &UCustomGameInstance::BeginLoadingScreen);
	//FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UCustomGameInstance::EndLoadingScreen);
}

/// <summary>
/// Wow!! A tick in the game instance??? No way!
/// For real tho, this is just a custom tick we made to have a tick event in the game instance since it doesn't exist by default
/// </summary>
void UCustomGameInstance::Tick(float DeltaTime)
{
	OnGameInstanceTick(DeltaTime);
}

/// <summary>
/// This returns if the default class is tickable
/// </summary>
bool UCustomGameInstance::IsTickable() const
{
	return true;
}

/// <summary>
/// This returns if the default class is tickable in the editor
/// </summary>
bool UCustomGameInstance::IsTickableInEditor() const
{
	return false;
}

/// <summary>
/// This returns if the default class can tick when the game is paused
/// </summary>
bool UCustomGameInstance::IsTickableWhenPaused() const
{
	return false;
}

/// <summary>
/// This returns a stat for steam achievements
/// </summary>
TStatId UCustomGameInstance::GetStatId() const
{
	return TStatId();
}

void UCustomGameInstance::BeginLoadingScreen(const FString& _mapName)
{
	//loadingScreen.bAutoCompleteWhenLoadingCompletes = false;
	//loadingScreen.MinimumLoadingScreenDisplayTime = 2.0f;
	//loadingScreen.MoviePaths.Add(TEXT("Videos/ROB_LoadingScreen"));
	////loadingScreen.bWaitForManualStop = false;
	//GetMoviePlayer()->SetupLoadingScreen(loadingScreen);
	//onLoadingStarted.Broadcast();
}

void UCustomGameInstance::EndLoadingScreen(UWorld* _inLoadedWorld)
{
	//GetMoviePlayer()->StopMovie();
	//onLoadingEnded.Broadcast();
}
