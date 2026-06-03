#include "GPE/PandaMiniGame.h"
#include <Utility.h>
#include <KismetProceduralMeshLibrary.h>
#include <Kismet/KismetArrayLibrary.h>
#include <Component/PlayerMovementComponent.h>

APandaMiniGame::APandaMiniGame()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	proceduralMesh = CreateDefaultSubobject<UProceduralMeshComponent>("ProdecuralMesh");
	scoreText = CreateDefaultSubobject<UTextRenderComponent>("ScoreText");
	timeText = CreateDefaultSubobject<UTextRenderComponent>("TimeText");
	camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	billboard = CreateDefaultSubobject<UBillboardComponent>("Billboard");
	playerTeleport = CreateDefaultSubobject<UBillboardComponent>("PlayerTeleport");

	mesh->SetupAttachment(RootComponent);
	proceduralMesh->SetupAttachment(RootComponent);
	scoreText->SetupAttachment(RootComponent);
	timeText->SetupAttachment(RootComponent);
	camera->SetupAttachment(RootComponent);
	billboard->SetupAttachment(RootComponent);
	playerTeleport->SetupAttachment(RootComponent);
}

void APandaMiniGame::BeginPlay()
{
	Super::BeginPlay();
}

void APandaMiniGame::EndPlay(EEndPlayReason::Type _reason)
{
	Super::EndPlay(_reason);
	if (timerRef.IsValid())
		WORLD->GetTimerManager().ClearTimer(timerRef);
}

void APandaMiniGame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (proceduralMeshes.IsEmpty())
		return;
	TArray<TObjectPtr<UProceduralMeshComponent>> _toDelete;
	for (TObjectPtr<UProceduralMeshComponent> _component : proceduralMeshes)
	{
		if (!IsValid(_component)) continue;
		FVector _scale = _component->GetRelativeScale3D();
		_scale.X -= DeltaTime / 5.0f;
		_scale.Y -= DeltaTime / 5.0f;
		_scale.Z -= DeltaTime / 5.0f;
		_scale.X = FMath::Clamp(_scale.X, 0.0f, 100.0f);
		_scale.Y = FMath::Clamp(_scale.Y, 0.0f, 100.0f);
		_scale.Z = FMath::Clamp(_scale.Z, 0.0f, 100.0f);
		if (_scale.X + _scale.Y + _scale.Z > 0)
			_component->SetRelativeScale3D(_scale);
		else
			_toDelete.Add(_component);
	}
	const int& _amount = _toDelete.Num();
	for (int _index = 0; _index < _amount; _index++)      
	{
		TObjectPtr<UProceduralMeshComponent> _element = _toDelete[0];
		_toDelete.Remove(_element);
		_element->DestroyComponent();
	}
}

void APandaMiniGame::ResetMiniGame()
{
	TOP<APlayerController> _controller = WORLD->GetFirstPlayerController();
	TOP<APawn> _pawn = _controller->GetPawn();
	_pawn->EnableInput(_controller);
	DisableInput(_controller);
	_controller->SetViewTargetWithBlend(_pawn, 0.0f);
	StopTimer();
	SetupTextVisibility(false);
	_pawn->SetActorHiddenInGame(false);
	onEnded.Broadcast();
}

void APandaMiniGame::SetupMiniGame()
{
	TOP<APlayerController> _controller = WORLD->GetFirstPlayerController();
	TOP<APawn> _pawn = _controller->GetPawn();
	_pawn->DisableInput(_controller);
	EnableInput(_controller);
	_controller->SetViewTargetWithBlend(this, 0.0f);
	score = 0;
	remainingTime = timeToComplete;
	SetupNextMesh();
	StartTimer();
	UpdateTexts();
	SetupTextVisibility(true);
	_pawn->TeleportTo(playerTeleport->GetComponentLocation(), FRotator::ZeroRotator);
	_pawn->SetActorHiddenInGame(true);
	if (startNode) startNode->Trigger();
	onStarted.Broadcast();
}

void APandaMiniGame::Slice()
{
	if (locked) return;
	FHitResult _result;
	const FVector& _start = billboard->GetComponentLocation();
	const FVector& _end = _start + FVector(0.0f, 0.0f, -500.0f);
	if (!WORLD->LineTraceSingleByChannel(_result, _start, _end, ECollisionChannel::ECC_Visibility)) return;
	UProceduralMeshComponent* _otherHalf;
	UKismetProceduralMeshLibrary::SliceProceduralMesh(proceduralMesh, _result.Location, GetActorRightVector() * -1.0f, true, _otherHalf, EProcMeshSliceCapOption::CreateNewSectionForCap, cutMaterial);
	if (!_otherHalf) return;
	proceduralMeshes.Add(_otherHalf);
	_otherHalf->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel12, ECollisionResponse::ECR_Ignore);
	_otherHalf->SetSimulatePhysics(true);
	_otherHalf->AddImpulse((GetActorForwardVector() * -200.0f) + (GetActorRightVector() * 20.0f) + FVector(0.0f, 0.0f, 200.0f), NAME_None, true);
	billboard->SetRelativeLocation(billboard->GetRelativeLocation() + FVector(0.0f, currentOffset, 0.0f));
	remainingAmountOfSlices--;
	if (remainingAmountOfSlices > 0) return;
	score++;
	locked = true;
	UpdateTexts();
	FTimerHandle _delay;
	WORLD->GetTimerManager().SetTimer(_delay, this, &APandaMiniGame::SetupNextMesh, 0.25f, false);
}

void APandaMiniGame::SetVictoryScore(const int& _victoryScore)
{
	victoryScore = _victoryScore;
	if (victoryScore == 1)
		Victory();
	else if (victoryScore == 2)
		Perfect();
}

void APandaMiniGame::StartTimer()
{
	WORLD->GetTimerManager().SetTimer(timerRef, this, &APandaMiniGame::TimerEvent, 1.0f, true);
}

void APandaMiniGame::StopTimer()
{
	WORLD->GetTimerManager().ClearTimer(timerRef);
}

void APandaMiniGame::TimerEvent()
{
	remainingTime--;
	UpdateTexts();
	if (remainingTime <= 0)
	{
		StopTimer();
		ResetMiniGame();
		if (score >= minimumScore)
		{
			if (score >= perfectScore)
			{
				Perfect();
			}
			else
			{
				Victory();
			}
		}
		else
		{
			Defeat();
		}
	}
}

void APandaMiniGame::Victory()
{
	if (victoryNode)
		victoryNode->Trigger();
	SetupTextVisibility(false);
	if (victoryScore < 1)
		victoryScore = 1;
}

void APandaMiniGame::Defeat()
{
	if (defeatNode)
		defeatNode->Trigger();
	SetupTextVisibility(false);
}

void APandaMiniGame::Perfect()
{
	if (perfectNode)
		perfectNode->Trigger();
	SetupTextVisibility(false);
	if (victoryScore < 2)
		victoryScore = 2;
}

void APandaMiniGame::SetupNextMesh()
{
	const FPandaMiniGameMeshData& _data = meshes[FMath::RandRange(0, meshes.Num() - 1)];
	currentOffset = _data.offset;
	mesh->SetStaticMesh(_data.mesh);
	proceduralMesh->ClearCollisionConvexMeshes();
	proceduralMesh->ClearAllMeshSections();
	UKismetProceduralMeshLibrary::CopyProceduralMeshFromStaticMeshComponent(mesh, 0, proceduralMesh, true);
	proceduralMesh->SetRelativeTransform(_data.transform);
	billboard->SetRelativeLocation(FVector(0.0f, 80.0f, 110.0f));
	remainingAmountOfSlices = _data.amountOfSlices;
	FTimerHandle _delay;
	WORLD->GetTimerManager().SetTimer(_delay, this, &APandaMiniGame::Unlock, 0.25f, false);
}

void APandaMiniGame::UpdateTexts()
{
	timeText->SetText(FText::FromString("Time Left: " + FString::FromInt(remainingTime)));
	FString _text = score >= minimumScore ? "Perfect: " : "Score: ";
	_text += FString::FromInt(score) + "/" + FString::FromInt((score >= minimumScore ? perfectScore : minimumScore));
	scoreText->SetText(FText::FromString(_text));
}

void APandaMiniGame::SetupTextVisibility(const bool& _newVisibility)
{
	scoreText->SetVisibility(_newVisibility);
	timeText->SetVisibility(_newVisibility);
}

void APandaMiniGame::Unlock()
{
	locked = false;
}

void APandaMiniGame::Interact_Implementation()
{
	SetupMiniGame();
}
