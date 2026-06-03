#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/SpotLightComponent.h>
#include "Components/DirectionalLightComponent.h"
#include "LightSystem/DynamicToggleable.h"
#include "DynamicLight.generated.h"

UCLASS(Abstract)
class ADynamicLight : public ADynamicToggleable
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "DayLight") TObjectPtr<ULightComponentBase> dayLightComponent = nullptr;
	UPROPERTY(EditAnywhere, Category = "NightLight") TObjectPtr<ULightComponentBase> nightLightComponent = nullptr;

public:	
	ADynamicLight();

private:
	UFUNCTION(CallInEditor, Category = "Debugs") void GoNightMode();
	UFUNCTION(CallInEditor, Category = "Debugs") void GoDayMode();

protected:
	template<typename LightClass>
	void CreateLight()
	{
		static_assert(TIsDerivedFrom<LightClass, ULightComponentBase>::IsDerived, "Must derive from ULightComponentBase");

		dayLightComponent = Cast<ULightComponentBase>(CreateDefaultSubobject<LightClass>("DayLight"));
		nightLightComponent = Cast<ULightComponentBase>(CreateDefaultSubobject<LightClass>("NightLight"));

		dayLightComponent->SetupAttachment(RootComponent);
		nightLightComponent->SetupAttachment(RootComponent);
	}
	virtual void BeginPlay() override;

public:	
	virtual void SetLightMode(const bool& _isNight) override;
};
