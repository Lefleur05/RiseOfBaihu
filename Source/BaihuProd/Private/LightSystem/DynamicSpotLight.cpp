#include "LightSystem/DynamicSpotLight.h"
#include "DynamicSpotLight.h"

/// <summary>
/// Constructor, creates a light type of SpotLight
/// </summary>
ADynamicSpotLight::ADynamicSpotLight()
{
	CreateLight<USpotLightComponent>();
}
