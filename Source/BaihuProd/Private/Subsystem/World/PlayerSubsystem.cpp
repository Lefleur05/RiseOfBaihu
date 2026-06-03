// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/World/PlayerSubsystem.h"
#include "Player/PlayerCharacter.h"

void UPlayerSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	APlayerController* _controller = GetWorld()->GetFirstLocalPlayerFromController()->PlayerController;
	if (!_controller) return;
	APlayerCharacter* _owner = Cast<APlayerCharacter>(_controller->GetCharacter());
	if (!_owner) return;
	GetWorld()->GetTimerManager().ClearAllTimersForObject(_owner);
}
