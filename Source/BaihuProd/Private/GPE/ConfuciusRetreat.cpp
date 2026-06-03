#include "GPE/ConfuciusRetreat.h"
#include "GameFramework/Character.h"
#include <Kismet/GameplayStatics.h>

/// <summary>
/// Constructor
/// </summary>
AConfuciusRetreat::AConfuciusRetreat()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(RootComponent);
}

/// <summary>
/// Triggering the connected node if valid
/// </summary>
void AConfuciusRetreat::RewardPlayerWithLore()
{
	//Add to the place where i can read the information (ui)
	if(nodeToTrigger)
		nodeToTrigger->Trigger();
	
	//Destroy(); //Don't destroy, this can be reinteract with
}

/// <summary>
/// This is called when the player interacts with the actor, if the player is valid, 
/// </summary>
void AConfuciusRetreat::Interact_Implementation()
{
	RewardPlayerWithLore();
}
