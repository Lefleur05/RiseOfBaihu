#include "LightSystem/DynamicPointLight.h"

/// <summary>
/// Constructor, creates a light type of PointLight
/// </summary>
ADynamicPointLight::ADynamicPointLight()
{
	CreateLight<UPointLightComponent>();
}
