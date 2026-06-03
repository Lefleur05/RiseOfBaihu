#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Utility.h"
#include "Nodes/BaseNode.h"
#include "../IA/InteractableInterface.h"
#include "JadeChallengePillar.generated.h"

UCLASS()
class AJadeChallengePillar : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRaceStarted, float, _raceTime);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRaceEnded, bool, _victory);

	UPROPERTY() TObjectPtr<AJadeChallengePillar> previousPillar = nullptr;
	UPROPERTY(EditAnywhere, meta = (EditCondition = "isFirst"), Category = "Settings", meta = (ToolTip = "The amount of time to reach the end of the race"))
	float raceTime = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") float currentTimeRemaining = 0.0f;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the pillar"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
private:
	UPROPERTY() FTimerHandle raceTimerHandle;
	UPROPERTY() FDateTime startTime;

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite) bool useInteract = false;
	UPROPERTY(EditAnywhere, BlueprintAssignable, BlueprintReadWrite, Category = "Events") FOnRaceStarted onRaceStarted;
	UPROPERTY(EditAnywhere, BlueprintAssignable, BlueprintReadWrite, Category = "Events") FOnRaceEnded onRaceEnded;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadOnly, meta = (ToolTip = "This value defines if this pillar is the start of the race"))
	bool isFirst = false;
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadOnly, meta = (ToolTip = "This will allow the current pillar when collided to show the next pillar. If the value is NONE, this pillar will be the end of the race"))
	TObjectPtr<AJadeChallengePillar> nextPillar = nullptr;

	UPROPERTY() FTimerHandle launchAfterFocusHandle;
	UPROPERTY() float timeForFocus = 3.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings") int perfectTime = 45;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings") TObjectPtr<ABaseNode> perfectNodeTrigger = nullptr;

public:
	FORCEINLINE bool IsStartPillar() const { return raceTime != 0.0f; }
	//FORCEINLINE FOnRaceStarted OnRaceStarted() const { return onRaceStarted; }
	//FORCEINLINE FOnRaceEnded OnRaceStarted() const { return onRaceEnded; }

public:	
	AJadeChallengePillar();

protected:
	virtual void BeginPlay() override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

private:
	void NeedStart(AActor* _otherActor);
	void LaunchAfterFocus();
	void Enable();
	void Disable();
	void DisableChain();
	void SetPreviousToNext();
	void StartChallenge();
	void CheckForVictory();
	void ChallengeVictory();
	void ChallengeFailed();
	void StartTimer();
	void StopTimer();
	UFUNCTION() void TimerTick();
	TOP<AJadeChallengePillar> GetFirstPillarInChain();

public:
	void Interact_Implementation() override;
};
