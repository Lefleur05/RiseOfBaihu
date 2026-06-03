#include "GPE/Nodes/RefillDashNode.h"
#include "GameFramework/Character.h"
#include "Player/Component/DashComponent.h"
#include "Kismet/GameplayStatics.h"

ARefillDashNode::ARefillDashNode()
{
    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
}

void ARefillDashNode::Trigger()
{
	CAST(ACharacter, _character, WORLD->GetFirstPlayerController()->GetPawn());
	if (!_character) return;
	UDashComponent* _dash = _character->FindComponentByClass<UDashComponent>();
	if (!_dash)return;
	_dash->ForceRefillDash();
	Super::Trigger();
}



