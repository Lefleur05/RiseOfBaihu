#include "LightSystem/DynamicRectLight.h"
#include <Components/RectLightComponent.h>

/// <summary>
/// Constructor, creates a light type of RectLight
/// </summary>
ADynamicRectLight::ADynamicRectLight()
{
	CreateLight<URectLightComponent>();
}
