#include "Widget/PanoramaUserWidget.h"

/// <summary>
/// Called to trigger a broadcast when a panorama cinematic ends
/// </summary>
void UPanoramaUserWidget::TriggerCinematicEnded()
{
	onCinematicEnded.Broadcast();
}
