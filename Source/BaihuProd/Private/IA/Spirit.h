#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include <GameFramework/FloatingPawnMovement.h>
#include <Components/TextRenderComponent.h>
#include "MoveOnSpline.h"
#include <GPE/Nodes/BaseNode.h>
#include "../Subsystem/World/FocusPointInterface.h"
#include <Components/SphereComponent.h>
#include "Spirit.generated.h"

class USpiritDetectionComponent;
class UMaskAttack;
UCLASS()
class ASpirit : public APawn, public IFocusPointInterface
{
	GENERATED_BODY()
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDestroy);
	UPROPERTY(BlueprintAssignable)FOnDestroy onDestroy;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
	UPROPERTY(BlueprintAssignable)FOnDeath onDeath;


	UPROPERTY(EditAnywhere) TObjectPtr<USkeletalMeshComponent> mesh = nullptr; // TODO => should be a skeletal mesh
	//UPROPERTY(EditAnywhere) TObjectPtr<UTextRenderComponent> textRender = nullptr; // TODO => remove debug
	UPROPERTY(EditAnywhere) TObjectPtr<UMoveOnSpline> moveOnSplineComponent = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<USpiritDetectionComponent> detectionComponent = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<USoundBase> deathSound = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UMaskAttack> maskAttack = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<USphereComponent> hitSphere = nullptr;

	UPROPERTY(EditAnywhere, Category = "Data") float walkSpeed = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Data") float runSpeed = 1000.0f;
	UPROPERTY(EditAnywhere, Category = "Data") float timeForDecreasingSpeed = 2.0f;
	UPROPERTY(EditAnywhere, Category = "Data") float timeToStartSlowDown = 2.0f;
	UPROPERTY(EditAnywhere, Category = "Data") float detectionRadius = 150.0f;
	UPROPERTY(EditAnywhere, Category = "Data",BlueprintReadWrite) bool isTuto = false;
	//UPROPERTY(EditAnywhere, Category = "Data") TObjectPtr<ASplineSpirit> spline = nullptr;

	UPROPERTY(EditAnywhere, Category = "Debug") bool useDebug = true;
	UPROPERTY(VisibleAnywhere, Category = "Debug") TObjectPtr<USceneComponent> cameraTransform = nullptr;
	//UPROPERTY(VisibleAnywhere, Category = "Debug") TArray<FText> statesText = { FText::FromString("WALK"), FText::FromString("SLOWING DOWN"), FText::FromString("RUN") };
	//UPROPERTY(EditAnywhere, Category = "Debug") TArray<FColor> colorsText = { FColor::Blue, FColor::Yellow, FColor::Red };

	// ACHIEVEMENT
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) 
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact"))
	TObjectPtr<ABaseNode> allSpiritCaptureTrigger = nullptr;

	bool isDead = false;

public:
	float GetDetectionRadius() { return detectionRadius; }
	bool GetIsFleeing() { return moveOnSplineComponent->GetIsFleeing() ; }
	FOnDestroy& GetOnDestroy() { return onDestroy; }
	FOnDeath& GetOnDeath() { return onDeath; }
	UFUNCTION(BlueprintCallable) UMoveOnSpline* GetMoveOnSplineComponent() { return moveOnSplineComponent; }
	UFUNCTION(BlueprintCallable) USpiritDetectionComponent* GetDetectionComponent() { return detectionComponent; }
	UFUNCTION(BlueprintCallable) USkeletalMeshComponent* GetMesh() { return mesh; }
	UFUNCTION(BlueprintCallable) UMaskAttack* GetAttackComponent() { return maskAttack; }

protected:
	ASplineSpirit* GetSpline() { return moveOnSplineComponent->GetSpline(); }

public:
	ASpirit();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	void InitMovement();
	UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION(BlueprintCallable)virtual void OnContact();
	UFUNCTION()virtual void CustomOnContact(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	void Debug();
	//void DisplayTextFacingCamera();
	void StopAllComponents();

private:
	//UFUNCTION() void UpdateText(ESpiritState _state);

public:
	void RegisterFocusPoint_Implementation() override;
	void Die();
	UFUNCTION(BlueprintCallable)void SaveDie();
};