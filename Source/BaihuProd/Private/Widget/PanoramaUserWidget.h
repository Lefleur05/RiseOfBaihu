#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PanoramaUserWidget.generated.h"

class APanorama;

UCLASS()
class UPanoramaUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnColorUpdated);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPanoramaCinematicEnded);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FLinearColor color = FLinearColor::White;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float fadeTime = 1.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable) FOnColorUpdated onColorUpdated;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable) FOnPanoramaCinematicEnded onCinematicEnded;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) TObjectPtr<APanorama> panoramaActor = nullptr;

public:
	FORCEINLINE void SetColor(const FLinearColor& _color) { color = _color; onColorUpdated.Broadcast(); }
	FORCEINLINE void SetPanoramaActor(TObjectPtr<APanorama> _panorama) { panoramaActor = _panorama; }
	FORCEINLINE float GetFadeTime() { return fadeTime; }

public:
	void TriggerCinematicEnded();
};
