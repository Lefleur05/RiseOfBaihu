#include "LightSystem/LightsSubsystem.h"
#include "LightSystem/DynamicLight.h"

/// <summary>
/// This is called by any DynamicToggleable Element to add it to the list
/// </summary>
void ULightsSubsystem::Register(TObjectPtr<ADynamicToggleable> _light)
{
	if (!allLights.Contains(_light))
		allLights.Add(_light);
}

/// <summary>
/// This is called by any DynamicToggleable Element to remove it from the list
/// </summary>
void ULightsSubsystem::Unregister(TObjectPtr<ADynamicToggleable> _light)
{
	if (allLights.Contains(_light))
		allLights.Remove(_light);
}

/// <summary>
/// This is called manually, in cpp or blueprint, to change the current level light state, either night or day
/// </summary>
void ULightsSubsystem::SetLightMode(const bool& _isNight)
{
	nightMode = _isNight;
	for (TObjectPtr<ADynamicToggleable> _light : allLights)
		_light->SetLightMode(_isNight);
	onModeChanged.Broadcast(nightMode);
}

/// <summary>
/// This is called automatically by unreal when changing world, removing all elements from the list
/// </summary>
void ULightsSubsystem::Deinitialize()
{
	allLights.Empty();
}
