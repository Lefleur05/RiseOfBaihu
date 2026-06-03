// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Component/AgilityComponent.h"
#include "Utility.h"
#include "Component/PlayerMovementComponent.h"
#include "Player/PlayerCharacter.h"
#include <Kismet/GameplayStatics.h>

// Sets default values for this component's properties
UAgilityComponent::UAgilityComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}

void UAgilityComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
	// ...
	
}

void UAgilityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
	// ...
}

void UAgilityComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	//Clear All Timer's when the player travel another level 
	CLEAR_TIMER(timerAgility);
	CLEAR_TIMER(timerAgilityCoolDown);
	//LOG_WARN("====================END PLAY======================");
}

void UAgilityComponent::Init()
{
	character = Cast<APlayerCharacter>(OWNER);
	if (!character)
		return;
	playerMovement = character->GetPlayerMovement();
}


void UAgilityComponent::StartAgility()
{	
	if (!canAgility) return;
	if (!character || !playerMovement|| !playerMovement->IsMovingOnGround()) return;
	if (!dataAsset) return;
	playerMovement->SetCanJump(false);

	FRotator _rotationController = character->GetControlRotation();
	character->SetStateOfBaihu(AGILITY);
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), dataAsset->agilityTimeDilatation);

	inAgility = true;
	playerMovement->SetLastVelocity(playerMovement->Velocity);
	TIMER(GetWorld(), timerAgility, EndAgility(), dataAsset->agilityMaxTime * dataAsset->agilityTimeDilatation);//Base time Dilatation is at 1

	//FRAME_LOG_CUSTOM("SPRING" + character->GetSpringArm()->GetComponentRotation().ToString(), Green);
}

void UAgilityComponent::EndAgility()
{
	if (!character || !inAgility)return;
	if (!dataAsset) return;

	if (GetWorld()->GetTimerManager().IsTimerActive(timerAgility))
		GetWorld()->GetTimerManager().ClearTimer(timerAgility);

	playerMovement->SetCanJump(true);
	//character->SetStateOfBaihu(character->GetLastState());
	//character->SetStateOfBaihu(EStateBaihu::IDLE);
	//Make A Function in Movement to know what state we are depending of the speed
	character->SetStateOfBaihu(character->GetPlayerMovement()->AnalyseStateBySpeed());
	const FRotator& _springRot = character->GetSpringArm()->GetComponentRotation();
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);

	if (!character->GetSpringArm())
	{
		inAgility = false;
		return;
	}
	playerMovement->Velocity = playerMovement->GetLastVelocity().Length() * character->GetSpringArm()->GetForwardVector();

	TIMER(GetWorld(), timerAgilityCoolDown, EndCoolDownAgility(), dataAsset->agilityCoolDown);

	inAgility = false;
	canAgility = false;
}

void UAgilityComponent::EndCoolDownAgility()
{
	canAgility = true;
	if (GetWorld()->GetTimerManager().IsTimerActive(timerAgilityCoolDown))
		GetWorld()->GetTimerManager().ClearTimer(timerAgilityCoolDown);
	if (GetWorld()->GetTimerManager().IsTimerActive(timerAgility))
		GetWorld()->GetTimerManager().ClearTimer(timerAgility);
}

