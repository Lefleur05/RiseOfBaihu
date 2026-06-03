#include "LightSystem/DynamicToggleable.h"
#include "LightSystem/LightsSubsystem.h"
#include "utility.h"

/// <summary>
/// Constructor
/// </summary>
ADynamicToggleable::ADynamicToggleable()
{
	PrimaryActorTick.bCanEverTick = false;
}

/// <summary>
/// BeginPlay, registering self to the subsystem
/// </summary>
void ADynamicToggleable::BeginPlay()
{
	Super::BeginPlay();
	SUBSYSTEM(ULightsSubsystem)->Register(this);
}

/// <summary>
/// EndPlay, unregistering self from the subsystem
/// </summary>
void ADynamicToggleable::EndPlay(const EEndPlayReason::Type _endPlayReason)
{
	SUBSYSTEM(ULightsSubsystem)->Unregister(this);
}

/// <summary>
/// Set light mode, a method overrideable from child classes
/// </summary>
void ADynamicToggleable::SetLightMode(const bool& _isNight)
{

}
