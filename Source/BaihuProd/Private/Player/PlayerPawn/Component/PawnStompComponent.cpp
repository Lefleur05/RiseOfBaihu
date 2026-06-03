#include "Player/PlayerPawn/Component/PawnStompComponent.h"
#include "Utility.h"
#include "Player/PlayerPawn/PlayerPawn.h"

UPawnStompComponent::UPawnStompComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UPawnStompComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void UPawnStompComponent::Init()
{
	pawn = Cast<APlayerPawn>(GetOwner());
	if (!pawn)return;
	playerMovement = pawn->GetPlayerMovement();
	LOG("Init");
}

void UPawnStompComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("MISSING DATA ASSET !!!", Red);
	UpdateStomp();
}

void UPawnStompComponent::StartStomp()
{
	if (!pawn || !playerMovement || pawn->CanJump())return;
	inStomp = true;
	pawn->SetStateOfBaihu(EBP_STOMP);

	lastVelocityForStomp = playerMovement->GetLastVelocity();
	if (playerMovement->GetInPropulse())
		playerMovement->EndPropulsion();
	if (TObjectPtr<UPawnDashComponent> _dash = pawn->GetDashComponent())
	{
		if (_dash->GetInDash())
			_dash->EndDashCoolDown();
	}

	//TODO canceled propulsion if bloque by an object
	//LOG_CUSTOM("Stomp", Emerald);
}

void UPawnStompComponent::UpdateStomp()
{
	if (!pawn || !playerMovement || !inStomp)return;
	if (pawn->CanJump())
	{
		if (dataAsset)
		{
			if (dataAsset->regainSpeedAllTime || (dataAsset->regainSpeedOnlyInSprint && playerMovement->GetIsStrpinting()))
				pawn->LaunchCharacterCustom(FVector(lastVelocityForStomp.X, lastVelocityForStomp.Y, 0.0f), true, false);
		}

		LOG_CUSTOM("EndStomp", Emerald);
		//character->SetStateOfBaihu(character->GetLastState());
		inStomp = false;

		return;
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
	pawn->LaunchCharacterCustom((-pawn->GetActorUpVector()) * dataAsset->stompPower * 100.0f, true, true);
	FRAME_LOG_CUSTOM("UpdateStomp", Emerald);
}