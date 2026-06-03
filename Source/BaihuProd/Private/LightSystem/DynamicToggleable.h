#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DynamicToggleable.generated.h"

UCLASS(Abstract)
class ADynamicToggleable : public AActor
{
	GENERATED_BODY()
	
public:	
	ADynamicToggleable();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type _endPlayReason) override;

public:	
	virtual void SetLightMode(const bool& _isNight);

};
