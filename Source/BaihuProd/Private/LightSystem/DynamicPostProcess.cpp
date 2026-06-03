#include "LightSystem/DynamicPostProcess.h"
#include "utility.h"

/// <summary>
/// Constructor
/// </summary>
ADynamicPostProcess::ADynamicPostProcess()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	dayPostProcessComponent = CreateDefaultSubobject<UPostProcessComponent>("DayPostProcess");
	nightPostProcessComponent = CreateDefaultSubobject<UPostProcessComponent>("NightPostProcess");
	dayPostProcessComponent->SetupAttachment(RootComponent);
	nightPostProcessComponent->SetupAttachment(RootComponent);
}

/// <summary>
/// Called when the world state switches to night mode
/// </summary>
void ADynamicPostProcess::GoNightMode()
{
	if (dayPostProcessComponent)
		dayPostProcessComponent->bEnabled = false;
	if (nightPostProcessComponent)
		nightPostProcessComponent->bEnabled = true;
}

/// <summary>
/// Called when the world state switches to day mode
/// </summary>
void ADynamicPostProcess::GoDayMode()
{
	if (dayPostProcessComponent)
		dayPostProcessComponent->bEnabled = true;
	if (nightPostProcessComponent)
		nightPostProcessComponent->bEnabled = false;
}

/// <summary>
/// BeginPlay
/// </summary>
void ADynamicPostProcess::BeginPlay()
{
	Super::BeginPlay();
	GoDayMode();
}

/// <summary>
/// Called to switch light mode
/// </summary>
void ADynamicPostProcess::SetLightMode(const bool& _isNight)
{
	if (_isNight)
		GoNightMode();
	else
		GoDayMode();
}
