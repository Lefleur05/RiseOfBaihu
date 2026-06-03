// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "Component/PawnDashComponent.h"
#include "Component/PawnStompComponent.h"
#include "Player/PlayerPawn/Component/PlayerPawnMovementComponent.h"
#include "Player/DataAsset/PlayerDataAsset.h"
#include "Components/BoxComponent.h"
#include "PlayerPawn.generated.h"


UENUM()
enum EStateBaihuPawn
{
	EBP_NONE,
	EBP_IDLE,
	EBP_WALK,
	EBP_RUN,
	EBP_SPRINT,
	EBP_BRAKE,
	EBP_HOOK,
	EBP_STOMP,
	EBP_SLOW,
	EBP_PROPULSION,
	EBP_AGILITY,
	EBP_CROUCH,
	EBP_SLIDE,
	EBP_MAX
};


UCLASS()
class APlayerPawn : public APawn
{
	GENERATED_BODY()
	
	//Camera
	UPROPERTY(EditAnywhere)TObjectPtr<USpringArmComponent> springArm = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UCameraComponent> camera = nullptr;
	//UPROPERTY(EditAnywhere) TObjectPtr<UCameraPlayerComponent> cameraParams = nullptr;
	//UPROPERTY(EditAnywhere) TObjectPtr<UCameraComponent> camera = nullptr;

	//Mesh
	UPROPERTY(EditAnywhere)TObjectPtr<USkeletalMeshComponent> mesh = nullptr;

public:
	//Body Collision
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TObjectPtr<UBoxComponent> bodyCollision = nullptr;
	//DataAsset
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TObjectPtr<UPlayerDataAsset> dataAsset = nullptr;

private:
	UPROPERTY(EditANywhere) bool canSwitchState = true;

	//State
	UPROPERTY(EditAnywhere) TEnumAsByte<EStateBaihuPawn> currentState = EBP_IDLE;
	UPROPERTY(EditAnywhere) TEnumAsByte<EStateBaihuPawn> lastState = EBP_NONE;

	UPROPERTY(EditAnywhere) bool inputBust = false;

	/*UPROPERTY(EditAnywhere)TObjectPtr<UHookComponent> hookComponent = nullptr;
	*/
	UPROPERTY(EditAnywhere)TObjectPtr<UPawnDashComponent> dashComponent = nullptr;
	UPROPERTY(EditAnywhere)TObjectPtr<UPawnStompComponent> stompComponent = nullptr;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)TObjectPtr<UPlayerPawnMovementComponent> movement = nullptr;

public:
	UFUNCTION(BlueprintCallable) USpringArmComponent* GetSpringArm();

	FORCEINLINE bool CanSwitchState() { return canSwitchState; }
	FORCEINLINE void SwitchState(bool _bool) { canSwitchState = _bool; }
	//FORCEINLINE TObjectPtr<UCameraComponent> GetCamera() { return camera; }
	FORCEINLINE TEnumAsByte<EStateBaihuPawn> GetCurrentState() { return currentState; }
	FORCEINLINE TEnumAsByte<EStateBaihuPawn> GetLastState() { return lastState; }
	//FORCEINLINE TObjectPtr<UCameraPlayerComponent> GetCamera() { return cameraParams; }
	//FORCEINLINE TObjectPtr<UHookComponent> GetHookComponent() { return hookComponent; }
	FORCEINLINE TObjectPtr<UPawnDashComponent> GetDashComponent() { return dashComponent; }
	FORCEINLINE TObjectPtr<UPawnStompComponent> GetStompComponent() { return stompComponent; }
	FORCEINLINE TObjectPtr<UPlayerPawnMovementComponent> GetPlayerMovement() { return movement; }
	FORCEINLINE TObjectPtr<UBoxComponent> GetBodyCollision() { return bodyCollision; }
	FORCEINLINE TObjectPtr<USkeletalMeshComponent> GetMesh() { return mesh; }

public:	
	// Sets default values for this actor's properties
	APlayerPawn();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:

	void SetStateOfBaihu(TEnumAsByte<EStateBaihuPawn> _state);
	void SetStateOnTick(TEnumAsByte<EStateBaihuPawn> _state);

	void OpenPauseMenu();

	void Interact();

	void IdleState();

	UFUNCTION(BlueprintCallable) void DisablePlayerInput();
	UFUNCTION(BlueprintCallable) void EnablePlayerInput();

	void LaunchCharacterCustom(FVector _launchVelocity, bool _XYOverride = false, bool _ZOverride = false);

	bool CanJump();

	bool BoxTraceUnderPlayer(FVector _boxSize);
};
