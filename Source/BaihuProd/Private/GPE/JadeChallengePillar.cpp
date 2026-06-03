#include "GPE/JadeChallengePillar.h"
#include "JadePillarSubsystem.h"
#include <Player/PlayerCharacter.h>
#include <Camera/CameraPlayerComponent.h>

/// <summary>
/// Constructor
/// </summary>
AJadeChallengePillar::AJadeChallengePillar()
{
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh->SetupAttachment(RootComponent);

	mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
}

/// <summary>
/// BeginPlay
/// </summary>
void AJadeChallengePillar::BeginPlay()
{
	Super::BeginPlay();
	if (useInteract)
		mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
	SetPreviousToNext();
	if (isFirst) {
		Enable();
	} else {
		Disable();
	}
}

/// <summary>
/// This is called when the player collides with the pillar, then checking if the challenge needs to start, update, or end
/// </summary>
void AJadeChallengePillar::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (useInteract) return;
	NeedStart(OtherActor);
}

void AJadeChallengePillar::NeedStart(AActor* _otherActor)
{
	if (!isFirst) return;
	APlayerCharacter* _player = Cast<APlayerCharacter>(_otherActor);
	if (!_player) return;

	Disable();

	if (IsValid(nextPillar))
		nextPillar->Enable();

	if (GetFirstPillarInChain() == this)
	{
		_player->GetCamera()->LaunchFocusOnSpecificActor(nextPillar, timeForFocus);
		TIMER(GetWorld(), launchAfterFocusHandle, LaunchAfterFocus(), timeForFocus);
		return;
	}

	LaunchAfterFocus();
	/*if (isFirst) {
		if (APlayerCharacter* _player = Cast<APlayerCharacter>(OtherActor)) {
			Disable();

			if (IsValid(nodeToTrigger))
				nodeToTrigger->Trigger();

			if (IsStartPillar()) {
				StartChallenge();
				onRaceStarted.Broadcast(raceTime);
			} else {
				CheckForVictory();
			}

			if (IsValid(nextPillar))
				nextPillar->Enable();
		}
	}*/
}

/// <summary>
/// This is called after the focus and zoom occured, allowing a more objective for the player
/// </summary>
void AJadeChallengePillar::LaunchAfterFocus()
{
	//Disable();

	if (IsValid(nodeToTrigger))
		nodeToTrigger->Trigger();

	if (IsStartPillar()) {
		StartChallenge();
		onRaceStarted.Broadcast(raceTime);
	}
	else {
		CheckForVictory();
	}

	/*if (IsValid(nextPillar))
		nextPillar->Enable();	*/
}

/// <summary>
/// This enable this pillar, setting it visible
/// </summary>
void AJadeChallengePillar::Enable()
{
	isFirst = true;
	RootComponent->SetVisibility(true, true);
}

/// <summary>
/// This disable this pillar, setting it invisible
/// </summary>
void AJadeChallengePillar::Disable()
{
	isFirst = false;
	RootComponent->SetVisibility(false, true);
	if (useInteract)
		mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
}

/// <summary>
/// This is called to disable this current pillar and the next pillar if valid (chain reaction)
/// </summary>
void AJadeChallengePillar::DisableChain()
{
	Disable();
	if (IsValid(nextPillar))
		nextPillar->DisableChain();
}

/// <summary>
/// Setup Next Pillar's Previous Pillar To Self
/// </summary>
void AJadeChallengePillar::SetPreviousToNext()
{
	if (IsValid(nextPillar))
		nextPillar->previousPillar = this;
}

/// <summary>
/// This starts the challenge by starting the timer
/// </summary>
void AJadeChallengePillar::StartChallenge()
{
	StartTimer();
}

/// <summary>
/// Check For Victory
/// </summary>
void AJadeChallengePillar::CheckForVictory()
{
	if (!IsValid(nextPillar)) {
		TOP<AJadeChallengePillar> _firstPillar = GetFirstPillarInChain();
		if (!_firstPillar->isFirst) {
			_firstPillar->ChallengeVictory();
		}
	}
}

/// <summary>
/// Called upon challenge victory, stopping the timer and saving the time to the subsystem
/// </summary>
void AJadeChallengePillar::ChallengeVictory()
{
	StopTimer();
	onRaceEnded.Broadcast(true);
	FTimespan _diff = FDateTime::Now() - startTime;
	TOP<UJadePillarSubsystem> _subsystem = SUBSYSTEM(UJadePillarSubsystem);
	const int& _seconds = _diff.GetTotalSeconds();
	const int& _milliseconds = fmod(_diff.GetTotalMilliseconds(), 1000.0);
	_subsystem->SetSeconds(_seconds);
	_subsystem->SetMilliseconds(_milliseconds);
	if (_seconds <= perfectTime)
		if (perfectNodeTrigger)
			perfectNodeTrigger->Trigger();
}

/// <summary>
/// This is called when the challenge failed, reseting the pillar
/// </summary>
void AJadeChallengePillar::ChallengeFailed()
{
	StopTimer();
	Enable();
	if (IsValid(nextPillar))
		nextPillar->DisableChain();
	onRaceEnded.Broadcast(false);
}

/// <summary>
/// This starts the timer calling "TimerTick"
/// </summary>
void AJadeChallengePillar::StartTimer()
{
	TIMER_LOOP(this, raceTimerHandle, TimerTick(), 1.0f, 1.0f);
	currentTimeRemaining = raceTime;
	startTime = FDateTime::Now();
}

/// <summary>
/// Resets the timer of the challenge
/// </summary>
void AJadeChallengePillar::StopTimer()
{
	GetWorldTimerManager().ClearTimer(raceTimerHandle);
}

/// <summary>
/// Called by the challenge timer, removing seconds by seconds to the time remaining and calling challenge failed if the time runs out
/// </summary>
void AJadeChallengePillar::TimerTick()
{
	currentTimeRemaining--;
	if (currentTimeRemaining <= 0.0f)
		ChallengeFailed();
}

/// <summary>
/// This returns the first pillar of the race challenge
/// </summary>
TOP<AJadeChallengePillar> AJadeChallengePillar::GetFirstPillarInChain()
{
	TOP<AJadeChallengePillar> currentPrevious = previousPillar;
	if (!currentPrevious) return this;
	while (IsValid(currentPrevious->previousPillar))
		currentPrevious = currentPrevious->previousPillar;
	return currentPrevious;
}

void AJadeChallengePillar::Interact_Implementation()
{
	if (!useInteract) return;
	NeedStart(WORLD->GetFirstPlayerController()->GetPawn());
}
