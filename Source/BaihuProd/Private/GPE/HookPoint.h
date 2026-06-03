// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/WidgetComponent.h>
#include "Components/BillboardComponent.h"
#include "Nodes/BaseNode.h"
#include "../Subsystem/World/FocusPointInterface.h"

#include "HookPoint.generated.h"

class UHookDataAsset;
class UHookPointDataAsset;
class UCurrentHookPointWidget;
class APlayerCharacter;

UENUM(BlueprintType)
enum class EHookType : uint8
{
	Swing     UMETA(DisplayName = "Swing"),
	Propulsion     UMETA(DisplayName = "Propulsion"),
	All     UMETA(DisplayName = "All")
};

UCLASS()
class AHookPoint : public AActor, public IFocusPointInterface
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, Category = "Settings", BlueprintReadWrite, meta = (AllowPrivateAccess = "true")) TObjectPtr<APlayerCharacter> player = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (AllowPrivateAccess = "true")) TObjectPtr<UStaticMeshComponent> mesh = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (AllowPrivateAccess = "true")) TObjectPtr<UBillboardComponent> offsetPosition = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings") EHookType hookToUse = EHookType::All;

	UPROPERTY(VisibleAnywhere, Category = "Settings|Debug") bool canDoPropulsion = true;

	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (AllowPrivateAccess = "true")) TObjectPtr<UHookDataAsset> hookDataAsset;

	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite, meta = (AllowPrivateAccess = "true")) TObjectPtr<UHookPointDataAsset> hookPointDataAsset;


	UPROPERTY(VisibleAnywhere, Category = "Settings")
	TObjectPtr<UWidgetComponent> hookUI = nullptr;

	UPROPERTY(VisibleAnywhere, Category = "Settings")
	TObjectPtr<UCurrentHookPointWidget> currentHookUI = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
public:	

	AHookPoint();

	UFUNCTION(BlueprintPure, Category = "Settings")
	EHookType GetHookToUse() const { return hookToUse; }
	UFUNCTION(BlueprintCallable) void ShowHookUI(bool _visible);
	void StartTimer();
	FORCEINLINE void SetCanDoPropulsion(const bool _canDoPropulsion) { canDoPropulsion = _canDoPropulsion; }
	FORCEINLINE bool GetCanDoPropulsion() { return canDoPropulsion; }
	void OnUse();

	FORCEINLINE FVector GetOffsetPosition() const { return offsetPosition->GetComponentLocation(); }


	void HideKeyUI(const bool _value);
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	void ShowKeyToUse();

public:
	void RegisterFocusPoint_Implementation() override;
};
