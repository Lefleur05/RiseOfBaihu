#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/PostProcessComponent.h>
#include "LightSystem/DynamicToggleable.h"
#include "DynamicPostProcess.generated.h"

UCLASS()
class ADynamicPostProcess : public ADynamicToggleable
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, Category = "DayPostProcess") TObjectPtr<UPostProcessComponent> dayPostProcessComponent = nullptr;
	UPROPERTY(EditAnywhere, Category = "NightPostProcess") TObjectPtr<UPostProcessComponent> nightPostProcessComponent = nullptr;

public:	
	ADynamicPostProcess();

private:
	UFUNCTION(CallInEditor, Category = "Debugs") void GoNightMode();
	UFUNCTION(CallInEditor, Category = "Debugs") void GoDayMode();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void SetLightMode(const bool& _isNight) override;
};
