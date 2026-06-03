#include "GPE/GoatMiniGame.h"
#include "GPE/GoatMiniGameObstacle.h"
#include "utility.h"
#include "Player/PlayerCharacter.h"

/// <summary>
/// Constructor
/// </summary>
AGoatMiniGame::AGoatMiniGame()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	minigameCamera = CreateDefaultSubobject<UCameraComponent>("MinigameCamera");
	playerMesh = CreateDefaultSubobject<USkeletalMeshComponent>("Player");
	playerCollisions = CreateDefaultSubobject<UBoxComponent>("PlayerCollisions");
	sideviewPosition = CreateDefaultSubobject<USceneComponent>("SideviewPosition");
	topviewPosition = CreateDefaultSubobject<USceneComponent>("TopviewPosition");

	mesh->SetupAttachment(RootComponent);
	minigameCamera->SetupAttachment(RootComponent);
	playerMesh->SetupAttachment(RootComponent);
	playerCollisions->SetupAttachment(playerMesh);
	sideviewPosition->SetupAttachment(RootComponent);
	topviewPosition->SetupAttachment(RootComponent);

	playerMesh->SetHiddenInGame(true);
}

/// <summary>
/// Tick
/// </summary>
void AGoatMiniGame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!isRunning) return;
	WORLD->GetFirstPlayerController()->GetPawn()->SetActorLocation(startLocation);
}

/// <summary>
/// Called when the minigame needs to start, will setup a bunch of variables and inputs for the mini game to work, then starting the level sequence for the rhythm
/// </summary>
void AGoatMiniGame::Start()
{
	isRunning = true;
	TOP<APlayerController> _playerController = WORLD->GetFirstPlayerController();
	startLocation = _playerController->GetPawn()->GetActorLocation();
	_playerController->SetViewTargetWithBlend(this);
	_playerController->GetPawn()->SetActorHiddenInGame(true);
	if (!levelSequence) return;
	ALevelSequenceActor* _actor = nullptr;
	ULevelSequencePlayer::CreateLevelSequencePlayer(WORLD, levelSequence, FMovieSceneSequencePlaybackSettings(), _actor);
	levelSequenceActor = _actor;
	if (!levelSequenceActor) return;
	levelSequenceActor->GetSequencePlayer()->Play();
	playerMesh->SetHiddenInGame(false);
	currentHealth = health;
	minigameCamera->SetWorldLocationAndRotation(sideviewPosition->GetComponentLocation(), sideviewPosition->GetComponentRotation());
	playerMesh->SetRelativeLocation(FVector(0.0f, 1580.0f, 0.0f));
	SetupInputs();
	if (startNode) startNode->Trigger();
	onStarted.Broadcast();
}

/// <summary>
/// Called to stop the mini game, reseting it to its default state and setting the inputs back to the player character
/// </summary>
void AGoatMiniGame::Stop()
{
	isRunning = false;
	TOP<APlayerController> _playerController = WORLD->GetFirstPlayerController();
	TOP<APawn> _pawn = _playerController->GetPawn();
	_playerController->SetViewTargetWithBlend(_pawn);
	_pawn->SetActorHiddenInGame(false);
	if (!levelSequenceActor) return;
	levelSequenceActor->Destroy();
	playerMesh->SetHiddenInGame(true);
	ResetCrouch();
	isTopView = false;
	RemoveInputs();
	onEnded.Broadcast();
}

/// <summary>
/// Called when the player hits an obstacle
/// </summary>
void AGoatMiniGame::Hit()
{
	if (!isRunning) return;
	currentHealth--;
	if (currentHealth > 0) return;
	Stop();
	if (!((minigameDone && retriggerNodes) || !minigameDone)) return;
	if (failedNode) failedNode->Trigger();
	if (hasIncreasingLives) health++;
}

/// <summary>
/// Called when the level sequenced finished, stopping the mini game and triggering victory nodes
/// </summary>
void AGoatMiniGame::Ended()
{
	if (!isRunning) return;
	if (!obstacles.IsEmpty()) return;
	Stop();
	if (!((minigameDone && retriggerNodes) || !minigameDone)) return;
	if (successNode) successNode->Trigger();
	if (fullLifeNode && health == currentHealth) fullLifeNode->Trigger();
	minigameDone = true;
}

/// <summary>
/// This is used to move the player camera to the top view for the second part of the mini game
/// </summary>
void AGoatMiniGame::GotTopView()
{
	isTopView = true;
	onGoTopView.Broadcast();
}

/// <summary>
/// Called by the level sequence to spawn a random obstacle on a random obstacle spline
/// </summary>
void AGoatMiniGame::SpawnObstacle()
{
	if (!isRunning) return;
	if (!obstacleClass) return;
	TOP<USplineComponent> _targetSpline = nullptr;
	const int& _splineIndex = FMath::RandRange(0, (isTopView ? obstaclesTopSplines.Num() : obstaclesSideSplines.Num()) - 1);
	_targetSpline = isTopView ? obstaclesTopSplines[_splineIndex] : obstaclesSideSplines[_splineIndex];
	TOP<AGoatMiniGameObstacle> _obstacle = nullptr;
	FActorSpawnParameters _params;
	_params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	_obstacle = WORLD->SpawnActor<AGoatMiniGameObstacle>(obstacleClass, _targetSpline->GetLocationAtSplinePoint(0, ESplineCoordinateSpace::Local), GetActorRotation(), _params);
	if (!_obstacle) return;
	_obstacle->SetSpline(_targetSpline);
	_obstacle->SetSpawnerReference(this);
	obstacles.Add(_obstacle);
	onObstacleSpawn.Broadcast(isTopView, _obstacle, _splineIndex);
}

/// <summary>
/// Called by the player to make the character jump over obstacles
/// </summary>
void AGoatMiniGame::Jump()
{
	if (!isRunning) return;
	if (isTopView) return;
	if (isJumping) return;
	if (isCrouched) return;
	isJumping = true;
	onJump.Broadcast();
}

/// <summary>
/// Called by the player to make the character crouch under obstacles
/// </summary>
void AGoatMiniGame::StartCrouch()
{
	if (!isRunning) return;
	if (isTopView) return;
	if (isJumping) return;
	if (isCrouched) return;
	isCrouched = true;
	onCrouch.Broadcast(isCrouched);
}

/// <summary>
/// Called when the player stops crouching to make the character stop crouching
/// </summary>
void AGoatMiniGame::StopCrouch()
{
	if (!isRunning) return;
	if (isTopView) return;
	ResetCrouch();
}

/// <summary>
/// Called by the reset of the mini game, resets its crouched state
/// </summary>
void AGoatMiniGame::ResetCrouch()
{
	if (isJumping) return;
	if (!isCrouched) return;
	isCrouched = false;
	onCrouch.Broadcast(isCrouched);
}

/// <summary>
/// Called by the player to move the character left or right to avoid obstacles
/// </summary>
void AGoatMiniGame::Move(const int& _direction)
{
	if (!isRunning) return;
	if (!isTopView) return;
	if (isMoving) return;
	isMoving = true;
	_direction < 0.0f ? onMoveLeft.Broadcast() : onMoveRight.Broadcast();
}

/// <summary>
/// This setups the inputs of the player for this mini game, connecting the keys to the corresponding methods
/// </summary>
void AGoatMiniGame::SetupInputs()
{
	CAST(APlayerCharacter, _character, WORLD->GetFirstPlayerController()->GetCharacter());
	if (!_character) return;
	TOP<UPlayerMovementComponent> _movement = _character->GetPlayerMovement();
	if (!_movement) return;
	_movement->GetOnJumpCalled().AddDynamic(this, &AGoatMiniGame::Jump);
	_movement->OnStartCrouch().AddDynamic(this, &AGoatMiniGame::StartCrouch);
	_movement->OnEndCrouch().AddDynamic(this, &AGoatMiniGame::StopCrouch);
	_movement->OnMoveLeft().AddDynamic(this, &AGoatMiniGame::MoveLeft);
	_movement->OnMoveRight().AddDynamic(this, &AGoatMiniGame::MoveRight);
}

/// <summary>
/// This removes the binding between the players keys inputs and their corresponding methods
/// </summary>
void AGoatMiniGame::RemoveInputs()
{
	CAST(APlayerCharacter, _character, WORLD->GetFirstPlayerController()->GetCharacter());
	if (!_character) return;
	TOP<UPlayerMovementComponent> _movement = _character->GetPlayerMovement();
	if (!_movement) return;
	_movement->GetOnJumpCalled().RemoveDynamic(this, &AGoatMiniGame::Jump);
	_movement->OnStartCrouch().RemoveDynamic(this, &AGoatMiniGame::StartCrouch);
	_movement->OnEndCrouch().RemoveDynamic(this, &AGoatMiniGame::StopCrouch);
	_movement->OnMoveLeft().RemoveDynamic(this, &AGoatMiniGame::MoveLeft);
	_movement->OnMoveRight().RemoveDynamic(this, &AGoatMiniGame::MoveRight);
}

/// <summary>
/// Called when the player wants to move left
/// </summary>
void AGoatMiniGame::MoveLeft()
{
	Move(-1);
}

/// <summary>
/// Called when the player wants to move right
/// </summary>
void AGoatMiniGame::MoveRight()
{
	Move(1);
}

/// <summary>
/// This is called when the player interacts with the mini game actor, to start the game
/// </summary>
void AGoatMiniGame::Interact_Implementation()
{
	if (isRunning) return;
	Start();
}

/// <summary>
/// Called by obstacles to remove an obstacle from the list, called when the obstacle either hit the player, or complete their movement along their spline
/// </summary>
void AGoatMiniGame::RemoveObstacle(TObjectPtr<AGoatMiniGameObstacle> _obstacle)
{
	obstacles.Remove(_obstacle);
}
