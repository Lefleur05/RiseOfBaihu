#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../IA/InteractableInterface.h"
#include <Camera/CameraComponent.h>
#include <Components/BoxComponent.h>
#include <Components/SplineComponent.h>
#include "LevelSequence.h"
#include <LevelSequencePlayer.h>
#include <LevelSequenceActor.h>
#include "Nodes/BaseNode.h"
#include "GoatMiniGame.generated.h"

class AGoatMiniGameObstacle;

UCLASS()
class AGoatMiniGame : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStarted);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnded);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnJump);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMoveLeft);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMoveRight);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGoTopView);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCrouch, bool, _crouchStatus);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnObstacleSpawn, bool, _isTopView, AGoatMiniGameObstacle*, _obstacle, int, _splineIndex);
	
protected:
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<UCameraComponent> minigameCamera = nullptr;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<USkeletalMeshComponent> playerMesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<UBoxComponent> playerCollisions = nullptr;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<USceneComponent> sideviewPosition;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<USceneComponent> topviewPosition;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TSubclassOf<AGoatMiniGameObstacle> obstacleClass;

private:
	UPROPERTY(EditAnywhere, Category = "Settings") int health = 10;
	UPROPERTY(EditAnywhere, Category = "Settings") bool retriggerNodes = false;
	UPROPERTY(EditAnywhere, Category = "Settings") bool hasIncreasingLives = false;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> startNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> failedNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> successNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> fullLifeNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ULevelSequence> levelSequence = nullptr;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isRunning = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isJumping = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isCrouched = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isMoving = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool minigameDone = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isTopView = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) FVector startLocation = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) TObjectPtr<ALevelSequenceActor> levelSequenceActor = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) TArray<TObjectPtr<AGoatMiniGameObstacle>> obstacles;

public:
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) int currentHealth = 0;

protected:
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TArray<TObjectPtr<USplineComponent>> obstaclesSideSplines;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TArray<TObjectPtr<USplineComponent>> obstaclesTopSplines;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnStarted onStarted;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnEnded onEnded;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnJump onJump;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnMoveLeft onMoveLeft;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnMoveRight onMoveRight;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnCrouch onCrouch;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnGoTopView onGoTopView;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnObstacleSpawn onObstacleSpawn;
	
public:
	AGoatMiniGame();

protected:
	virtual void Tick(float DeltaTime) override;

private:
	void Start();
	void Stop();
	void ResetCrouch();
	void Move(const int& _direction);
	void SetupInputs();
	void RemoveInputs();
	UFUNCTION(BlueprintCallable) void Ended();
	UFUNCTION(BlueprintCallable) void GotTopView();
	UFUNCTION(BlueprintCallable) void SpawnObstacle();

public:
	void Interact_Implementation() override;
	void RemoveObstacle(TObjectPtr<AGoatMiniGameObstacle> _obstacle);
	void Hit();
	UFUNCTION() void Jump();
	UFUNCTION() void StartCrouch();
	UFUNCTION() void StopCrouch();
	UFUNCTION() void MoveLeft();
	UFUNCTION() void MoveRight();
};
