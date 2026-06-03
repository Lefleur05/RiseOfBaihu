#include "GPE/Nodes/TeleportNode.h"
#include "utility.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

/// <summary>
/// Constructor
/// </summary>
ATeleportNode::ATeleportNode()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
}

/// <summary>
/// Called when triggered by another node, will teleport the player character (if found) to the location of this node, while reseting the player velocity if precised in the parameters
/// </summary>
void ATeleportNode::Trigger()
{
	CAST(ACharacter, _character, WORLD->GetFirstPlayerController()->GetPawn());
	if (!_character) return;
	_character->TeleportTo(GetActorLocation(), GetActorRotation());
	if (resetVelocity)
		_character->GetCharacterMovement()->Velocity = FVector::Zero();
	Super::Trigger();
}
