#include "GPE/Nodes/TextImageNode.h"
#include <Kismet/GameplayStatics.h>

/// <summary>
/// Called when triggered by another node, will create the specified widget from the parameters and set some variables in it, before finally showing it to the player screen
/// </summary>
void ATextImageNode::Trigger()
{
	TOP<UNodeWidget> _widget = CreateWidget<UNodeWidget>(WORLD->GetGameInstance(), widgetToCreate);
	if (_widget)
	{
		_widget->SetText(text.ToString());
		_widget->SetTexture(texture);
		_widget->AddToViewport();
		TOP<APlayerController> _playerController = WORLD->GetFirstPlayerController();
		if (!_playerController) return;
		_playerController->SetInputMode(FInputModeUIOnly());
		_playerController->SetShowMouseCursor(true);
		_playerController->FlushPressedKeys();
	}
	Super::Trigger();
}
