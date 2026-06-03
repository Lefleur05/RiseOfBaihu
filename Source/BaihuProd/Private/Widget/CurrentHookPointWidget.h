// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include <Components/Image.h>
#include "CurrentHookPointWidget.generated.h"

class UCustomGameInstance;

/**
 *
 */
UCLASS()
class UCurrentHookPointWidget : public UUserWidget
{
	GENERATED_BODY()

	TObjectPtr<UCustomGameInstance> gameInstance = nullptr;

protected:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget)) TObjectPtr<UImage>  image_Point;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget)) TObjectPtr<UImage>  image_Ring;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget)) TObjectPtr<UImage>  image_Key;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UTexture2D> imageKeyboard = nullptr;
	UPROPERTY(EditAnywhere) bool hideKeyImage = false;
public:
	void ChangeSizeImageRingByDistance(const float _currentDist, const float _targetDist);
	void HideKeyImage(const bool _value);
	//TObjectPtr<UImage> GetImageKey() { return image_Key; }
};
