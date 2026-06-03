#include "GPE/Nodes/SoundWaveNode.h"
#include <Kismet/GameplayStatics.h>

/// <summary>
/// Called when triggered by another node, will play a 2D sound
/// </summary>
void ASoundWaveNode::Trigger()
{
	UGameplayStatics::PlaySound2D(this, soundWave);
	Super::Trigger();
}
