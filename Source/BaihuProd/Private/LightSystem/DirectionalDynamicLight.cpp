#include "LightSystem/DirectionalDynamicLight.h"
#include "Components/DirectionalLightComponent.h"

/// <summary>
/// Constructor, creates a light type of DirectionalLight
/// </summary>
ADirectionalDynamicLight::ADirectionalDynamicLight()
{
	CreateLight<UDirectionalLightComponent>();
}

void ADirectionalDynamicLight::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);
}