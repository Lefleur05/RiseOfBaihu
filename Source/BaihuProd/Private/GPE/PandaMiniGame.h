#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../IA/InteractableInterface.h"
#include "ProceduralMeshComponent.h"
#include <Components/TextRenderComponent.h>
#include <Components/BillboardComponent.h>
#include <Camera/CameraComponent.h>
#include <InputMappingContext.h>
#include "Nodes/BaseNode.h"
#include "PandaMiniGame.generated.h"

USTRUCT(BlueprintType)
struct FPandaMiniGameMeshData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<UStaticMesh> mesh;
	UPROPERTY(EditAnywhere, Category = "Settings") FTransform transform;
	UPROPERTY(EditAnywhere, Category = "Settings") int amountOfSlices;
	UPROPERTY(EditAnywhere, Category = "Settings") float offset;
};

UCLASS()
class APandaMiniGame : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStarted);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnded);
	
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh;
	UPROPERTY(EditAnywhere) TObjectPtr<UProceduralMeshComponent> proceduralMesh;
	UPROPERTY(EditAnywhere) TObjectPtr<UTextRenderComponent> scoreText;
	UPROPERTY(EditAnywhere) TObjectPtr<UTextRenderComponent> timeText;
	UPROPERTY(EditAnywhere) TObjectPtr<UCameraComponent> camera;
	UPROPERTY(EditAnywhere) TObjectPtr<UBillboardComponent> billboard;
	UPROPERTY(EditAnywhere) TObjectPtr<UBillboardComponent> playerTeleport;

	UPROPERTY(EditAnywhere, Category = "Settings") int timeToComplete = 25;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") FTimerHandle timerRef;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> startNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> defeatNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> victoryNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<ABaseNode> perfectNode = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") int currentSlices = 0;
	UPROPERTY(EditAnywhere, Category = "Settings") TArray<FPandaMiniGameMeshData> meshes;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") float currentOffset = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") int remainingAmountOfSlices = 0;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") FPandaMiniGameMeshData randomMesh;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") TArray<TObjectPtr<UProceduralMeshComponent>> proceduralMeshes;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") bool locked = false;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<UMaterialInstance> cutMaterial;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Debugs") int remainingTime = 0;
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite) int minimumScore = 5;
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite) int perfectScore = 8;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) int score = 0;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) int victoryScore = 0;

protected:
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnStarted onStarted;
	UPROPERTY(EditAnywhere, Category = "Events", BlueprintReadWrite, BlueprintAssignable) FOnEnded onEnded;

public:	
	APandaMiniGame();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type _reason) override;
	virtual void Tick(float DeltaTime) override;

private:
	UFUNCTION(BlueprintCallable) void ResetMiniGame();
	UFUNCTION(BlueprintCallable) void SetupMiniGame();
	UFUNCTION(BlueprintCallable) void Slice();
	UFUNCTION(BlueprintCallable) void SetVictoryScore(const int& _victoryScore);
	void StartTimer();
	void StopTimer();
	UFUNCTION() void TimerEvent();
	void Victory();
	void Defeat();
	void Perfect();
	void SetupNextMesh();
	void UpdateTexts();
	void SetupTextVisibility(const bool& _newVisibility);
	UFUNCTION() void Unlock();

public:
	void Interact_Implementation() override;

};
