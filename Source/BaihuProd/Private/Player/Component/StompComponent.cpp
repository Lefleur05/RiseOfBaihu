// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Component/StompComponent.h"
#include "Utility.h"
#include "Player/PlayerCharacter.h"
#include "Player/Component/HookComponent.h"

// Sets default values for this component's properties
UStompComponent::UStompComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UStompComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
	// ...

}

void UStompComponent::Init()
{
	character = Cast<APlayerCharacter>(GetOwner());
	if (!character)return;
	charMoveComp = character->GetCharacterMovement();
	playerMovement = character->GetPlayerMovement();
}


// Called every frame
void UStompComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
	UpdateStomp();
	// ...
}

void UStompComponent::StartStomp()
{
	if (!character || !playerMovement || character->CanJump())return;
	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent())
		if (_hook->UsingHook())
			return;
	inStomp = true;
	character->SetStateOfBaihu(STOMP);


	lastVelocityForStomp = playerMovement->GetLastVelocity();
	if (TObjectPtr<UPropulsionComponent> _propulsionComponent = character->GetPropulsionComponent()) {
		if (_propulsionComponent->GetInPropulse())
			_propulsionComponent->EndPropulsion();
	}
	if (TObjectPtr<UDashComponent> _dash = character->GetDashComponent())
	{
		if (_dash->GetInDash())
			_dash->EndDashCoolDown();
	}
}

void UStompComponent::UpdateStomp()
{
	if (!character || !playerMovement || !inStomp)return;

	if (TObjectPtr<UHookComponent> _hook = character->GetHookComponent()) {


		if (character->CanJump() || _hook->UsingHook())
		{
			if (dataAsset)
			{
				if (dataAsset->regainSpeedAllTime || (dataAsset->regainSpeedOnlyInSprint && playerMovement->GetIsStrpinting()))
					character->LaunchCharacter(FVector(lastVelocityForStomp.X, lastVelocityForStomp.Y, 0.0f), true, false);
			}
			//character->SetStateOfBaihu(character->GetLastState());
			inStomp = false;
			return;
		}

	}
	//FVector _loc = character->GetActorLocation();
	//FHitResult _results;
	//bool _onGround = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),
	//	_loc,
	//	_loc + (-character->GetActorUpVector()) * stompPower,
	//	objectCanGetUpLayer,
	//	false,
	//	TArray<AActor*>(),
	//	EDrawDebugTrace::ForDuration,
	//	_results,
	//	true);
	//bool _result = character->SetActorLocation(FVector(_loc.X, _loc.Y, _loc.Z - 130.0f), true);

	//character->LaunchCharacter(FVector(0.0f, 0.0f, -stompPower * 100.0f), true, true);
	if (!dataAsset)return;
	character->LaunchCharacter((-character->GetActorUpVector()) * dataAsset->stompPower * 100.0f, true, true);

}

