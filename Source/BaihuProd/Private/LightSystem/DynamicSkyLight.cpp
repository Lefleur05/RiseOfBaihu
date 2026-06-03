#include "LightSystem/DynamicSkyLight.h"
#include "Components/SkyLightComponent.h"

/// <summary>
/// Constructor, creates a light type of SkyLight
/// </summary>
ADynamicSkyLight::ADynamicSkyLight()
{
	CreateLight<USkyLightComponent>();
}
