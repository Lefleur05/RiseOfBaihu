// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/CurrentHookPointWidget.h"
#include <CustomGameInstance.h>


void UCurrentHookPointWidget::NativeConstruct()
{
	Super::NativeConstruct();

	gameInstance = GetWorld()->GetGameInstance<UCustomGameInstance>();

	image_Key->SetVisibility(ESlateVisibility::Hidden);
}

void UCurrentHookPointWidget::ChangeSizeImageRingByDistance(const float _currentDist, const float _targetDist)
{
	if (!image_Ring) return;

	float _ratio = 0.f;

	if (_currentDist >= _targetDist)
	{
		_ratio = FMath::Clamp((_currentDist - _targetDist) / _targetDist, 0.f, 1.f);
	}

	FVector2D _newScale(_ratio + 0.07f, _ratio + 0.07f);
	image_Ring->SetRenderScale(_newScale);

	if (hideKeyImage)
		return;

	if (_ratio <= 0.f) {
		image_Key->SetVisibility(ESlateVisibility::Visible);
	}
	else if (_ratio > 0.f)
		image_Key->SetVisibility(ESlateVisibility::Hidden);

}

void UCurrentHookPointWidget::HideKeyImage(const bool _value)
{
	if (_value)
		image_Key->SetVisibility(ESlateVisibility::Hidden);
	else
		image_Key->SetVisibility(ESlateVisibility::Visible);
	hideKeyImage = _value;
}
