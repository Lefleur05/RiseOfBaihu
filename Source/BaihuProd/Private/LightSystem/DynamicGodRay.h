#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightSystem/DynamicToggleable.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "DynamicGodRay.generated.h"

UCLASS()
class ADynamicGodRay : public ADynamicToggleable
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> dayMeshComponent = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> nightMeshComponent = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UMaterialInterface> baseMaterial = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UMaterialInstanceDynamic> dynMat = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float opacity = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float nearFadeDistance = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float panningSpeed = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float textureContrast = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float textureScaleX = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) float textureScaleY = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "!useCustomMaterial")) FLinearColor color;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite) float beamLenght;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite) float beamRadius;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool useCustomMaterial = false;
	
public:	
	ADynamicGodRay();
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)override;
#endif

private:
	UFUNCTION(CallInEditor, Category = "Debugs") void GoNightMode();
	UFUNCTION(CallInEditor, Category = "Debugs") void GoDayMode();
	UFUNCTION(BlueprintCallable) void UpdateMaterial();
	UFUNCTION(BlueprintCallable) void SetParameters(const float& _opacity, const float& _nearFadeDistance, const float& _panningSpeed, const float& _textureContrast, const float& _textureScaleX, const float& _textureScaleY, const FLinearColor& _color);

protected:
	virtual void BeginPlay() override;

public:	
	virtual void SetLightMode(const bool& _isNight) override;

private:
	void SetUseMaterial();
	UFUNCTION(CallInEditor) void SetDynMaterial();
};
