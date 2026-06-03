#include "LightSystem/DynamicLight.h"
#include "utility.h"
#include "LightSystem/LightsSubsystem.h"

/// <summary>
/// Constructor
/// </summary>
ADynamicLight::ADynamicLight()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
}

/// <summary>
/// Called to switch to night mode
/// </summary>
void ADynamicLight::GoNightMode()
{
	if (dayLightComponent)
		dayLightComponent->SetVisibility(false);
	if (nightLightComponent)
		nightLightComponent->SetVisibility(true);
}

/// <summary>
/// Called to switch to day mode
/// </summary>
void ADynamicLight::GoDayMode()
{
	if (dayLightComponent)
		dayLightComponent->SetVisibility(true);
	if (nightLightComponent)
		nightLightComponent->SetVisibility(false);
}

/// <summary>
/// BeginPlay
/// </summary>
void ADynamicLight::BeginPlay()
{
	Super::BeginPlay();
	GoDayMode();
}

/// <summary>
/// Switch between day and night mode
/// </summary>
void ADynamicLight::SetLightMode(const bool& _isNight)
{
	if (_isNight)
		GoNightMode();
	else
		GoDayMode();
}
