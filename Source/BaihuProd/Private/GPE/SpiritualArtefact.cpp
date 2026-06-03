#include "GPE/SpiritualArtefact.h"
#include "GPE/SpiritualNode.h"
#include "GameFramework/Character.h"

ASpiritualArtefact::ASpiritualArtefact()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(RootComponent);


}

void ASpiritualArtefact::AddNode(ASpiritualNode* _nodeToAdd)
{
	if (!_nodeToAdd || nodesToDestroy.Contains(_nodeToAdd))return;
	if (!CanAdd())return;
	//_nodeToAdd->SetSpiritualArtefact(this); !!!!!!!!!!!!!!!!!!!!
	nodesToDestroy.Add(_nodeToAdd);
}

void ASpiritualArtefact::RemoveDestroyedNode(ASpiritualNode* _nodeToAdd)
{
	if (!_nodeToAdd || !nodesToDestroy.Contains(_nodeToAdd))return;
	nodesToDestroy.Remove(_nodeToAdd);
	CheckRecover();
}

//overlap to retrieve the reward
void ASpiritualArtefact::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (!OtherActor || !CanBeRecover())return;

	ACharacter* _player = Cast<ACharacter>(OtherActor);
	if (!_player)return;

	Reward(_player);
	onCollected.Broadcast();
}

void ASpiritualArtefact::Reward(ACharacter* _player)
{
	//Add skin to player

	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	Destroy();
}

//Check if can be recover
void ASpiritualArtefact::CheckRecover()
{
	if (CanBeRecover())
	{
		onStopNS.Broadcast();
		mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	}
}

