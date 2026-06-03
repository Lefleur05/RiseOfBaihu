#pragma once

#include "CoreMinimal.h"
#include "LightSystem/DynamicToggleable.h"
#include <NiagaraSystem.h>
#include <NiagaraComponent.h>
#include <NiagaraFunctionLibrary.h>
#include "DynamicFX.generated.h"

UCLASS()
class ADynamicFX : public ADynamicToggleable
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UNiagaraComponent> dayNiagaraComponent = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UNiagaraComponent> nightNiagaraComponent = nullptr;

public:
	ADynamicFX();

private:
	UFUNCTION(CallInEditor, Category = "Debugs") void GoNightMode();
	UFUNCTION(CallInEditor, Category = "Debugs") void GoDayMode();

protected:
	virtual void BeginPlay() override;

public:
	virtual void SetLightMode(const bool& _isNight) override;
	
};
