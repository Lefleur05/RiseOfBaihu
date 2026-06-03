#include "GPE/SpiritualNode.h"
#include "GPE/SpiritualArtefact.h"
#include "GameFramework/Character.h"
#include <Kismet/KismetSystemLibrary.h>

ASpiritualNode::ASpiritualNode()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(RootComponent);

	glowLight = CreateDefaultSubobject<UPointLightComponent>("GlowLight");
	glowLight->SetupAttachment(mesh);
	glowLight->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	glowLight->SetIntensity(30.0f);
	glowLight->SetLightColor(FLinearColor::Green);
	glowLight->SetAttenuationRadius(500.0f);
	glowLight->bUseInverseSquaredFalloff = false;
	glowLight->SetMobility(EComponentMobility::Movable);
	glowLight->SetCastShadows(false);

}

void ASpiritualNode::BeginPlay()
{
	Super::BeginPlay();
	InitNode();
	
}

//Set the artefact
void ASpiritualNode::SetSpiritualArtefact(ASpiritualArtefact* _spiritualArtefact)
{
	artefactRef = _spiritualArtefact;
}

//Add the node to the artefact
void ASpiritualNode::InitNode()
{
	if (!artefactRef)return;
	artefactRef->AddNode(this);
}

void ASpiritualNode::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (!OtherActor || !artefactRef)return;

	if (!Cast<ACharacter>(OtherActor))return;

	OnCollided();
}

void ASpiritualNode::OnCollided()
{
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	artefactRef->RemoveDestroyedNode(this);
	onNodeDestroyed.Broadcast(); //call in bp to destroy sound, fx, actor

	//call with the fx in the bp with the broadcast event
	//Destroy();
}