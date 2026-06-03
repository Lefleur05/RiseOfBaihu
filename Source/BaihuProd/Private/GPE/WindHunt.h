// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/SplineComponent.h>
#include <Components/BoxComponent.h>
#include "NiagaraComponent.h"
#include "Nodes/BaseNode.h"
#include "WindHunt.generated.h"

UCLASS()
class AWindHunt : public AActor
{	
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWindHuntEvent);
	
	UPROPERTY(EditAnywhere) TObjectPtr<USplineComponent> spline = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent> endBox = nullptr;
	UPROPERTY(VisibleAnywhere) TArray<FSplinePoint> allPoints = TArray<FSplinePoint>();
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UNiagaraComponent>> allNiagara = TArray<TObjectPtr<UNiagaraComponent>>();
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings|Niagara") TObjectPtr<UNiagaraSystem> niagaraToSpawn = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings|Niagara") float capsuleHeight = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Niagara", meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0")) float capsuleLocationOnSpline = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Settings|Niagara") float windForce = 400.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Niagara") float capsuleRadius = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Settings|Debug|Niagara") float debugDuration = 5.f;
public:	
	AWindHunt();

public:
	UPROPERTY(BlueprintAssignable) FOnWindHuntEvent onWindHuntEvent;


protected:

	virtual void BeginPlay() override;

	void Init();
	void SetPositionEndBox();
	void SpawnAllNiagara();

	UFUNCTION() void OnEndBoxBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable) void Triggered();

	UFUNCTION(CallInEditor, Category = "Settings|Debug|Niagara") void ShowDebugCapsuleNiagara();
	UFUNCTION(CallInEditor, Category = "Settings|Debug|Niagara") void RespawnAllNiagara();
	UFUNCTION(CallInEditor, Category = "Settings|Debug|Niagara") void DestroyAllNiagara();

	void ResetAllAray();
};
