#pragma once

#include "CoreMinimal.h"
#include "LightSystem/DynamicLight.h"
#include "DirectionalDynamicLight.generated.h"

UCLASS()
class ADirectionalDynamicLight : public ADynamicLight
{
	GENERATED_BODY()

public:
	ADirectionalDynamicLight();
protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
};
