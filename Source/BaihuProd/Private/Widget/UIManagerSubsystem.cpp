#include "Widget/UIManagerSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "utility.h"

/// <summary>
/// THIS CLASS IS NOT USED ANYMORE
/// </summary>
void UUIManagerSubsystem::OpenWidget(UUserWidget* _widget, int _zIndex)
{
	if (currentWidget == _widget)
	{
		_widget->Destruct();
		LOG_CUSTOM_TIME(FString("Widget " + _widget->GetName() + " already opened!"), Magenta, 3.0f);
		return;
	}
	if (currentWidget)
	{
		currentWidget->RemoveFromParent();
		currentWidget->Destruct();
		currentWidget = nullptr;
	}
	currentWidget = _widget;
	currentWidget->AddToViewport(_zIndex);
	LOG_CUSTOM_TIME(FString("Opened widget " + _widget->GetName() + " at zIndex " + FString::FromInt(_zIndex)), Magenta, 3.0f);
}
