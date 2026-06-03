#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LightsSubsystem.generated.h"

class ADynamicToggleable;

UCLASS()
class ULightsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnModeChanged, bool, _isNight);

	UPROPERTY(EditAnywhere) TArray<TObjectPtr<ADynamicToggleable>> allLights = TArray<TObjectPtr<ADynamicToggleable>>();

protected:
	UPROPERTY(EditAnywhere, BlueprintAssignable, BlueprintReadWrite, Category = "Settings") FOnModeChanged onModeChanged;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings") bool nightMode = false;

public:
	FORCEINLINE UFUNCTION(BlueprintCallabke) FOnModeChanged& OnModeChanged() { return onModeChanged; }
	FORCEINLINE UFUNCTION(BlueprintCallable) bool GetNightMode() const { return nightMode; }

public:
	void Register(TObjectPtr<ADynamicToggleable> _light);
	void Unregister(TObjectPtr<ADynamicToggleable> _light);
	UFUNCTION(BlueprintCallable) void SetLightMode(const bool& _isNight);

protected:
	virtual void Deinitialize() override;
};
