#include "GPE/Nodes/SpawnFXOnActorNode.h"

void ASpawnFXOnActorNode::BeginPlay()
{
	Super::BeginPlay();

	if(targetedActor)
		actorLocation = targetedActor->GetActorLocation();

	actorLocation += offset;
}

void ASpawnFXOnActorNode::Trigger()
{
	if (!targetedActor || !fxToSpawn)return;

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(WORLD, fxToSpawn, actorLocation, targetedActor->GetActorRotation());

	Super::Trigger();
}
