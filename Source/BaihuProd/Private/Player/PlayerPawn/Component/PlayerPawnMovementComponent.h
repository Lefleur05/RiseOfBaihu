// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include <EnhancedInputLibrary.h>
#include <GameFramework/CharacterMovementComponent.h>
#include "Player/DataAsset/PlayerMovementDataAsset.h"

#include "PlayerPawnMovementComponent.generated.h"

USTRUCT() struct FStatePawn
{
	GENERATED_BODY()

	FTimerHandle run;
};


class APlayerPawn;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UPlayerPawnMovementComponent : public UFloatingPawnMovement
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere) TObjectPtr<UPlayerMovementDataAsset> dataAsset = nullptr;

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerPawn> playerPawn = nullptr;

	UPROPERTY(EditAnywhere) FVector startDashVelocity;

	#pragma region Gravity
	UPROPERTY(EditAnywhere) bool enableGravity = true;
	UPROPERTY(EditAnywhere) float gravityPower = 98.0f;
	UPROPERTY(EditAnywhere) FVector gravityDirection = FVector::DownVector;

	UPROPERTY(EditAnywhere) bool simulatePhysics = false;
	UPROPERTY(EditAnywhere) bool lockRotationX = false;
	UPROPERTY(EditAnywhere) bool lockRotationY = false;
	#pragma endregion

	#pragma region Movement
	UPROPERTY(EditAnywhere) FStatePawn state;

	UPROPERTY(EditAnywhere) float walkableFloorAngle = 45.0f;

	UPROPERTY(EditAnywhere) bool canMove = true;
	UPROPERTY(EditAnywhere) bool canRotate = true;

	UPROPERTY() float speed = 100.0f;

	UPROPERTY(EditAnywhere) bool stateRun = false;
	UPROPERTY(EditAnywhere) bool stateWalk = false;

	UPROPERTY(EditAnywhere) bool stateStomp = false;

	UPROPERTY(EditAnywhere) bool stateSprint = false;

	UPROPERTY(EditAnywhere) bool stateIdle = false;

	UPROPERTY(EditAnywhere) bool orienteToMovement = true;
	UPROPERTY(EditAnywhere) float orienteToMovementSpeed = 500.0f;

	UPROPERTY() FVector2D movementInput = FVector2D(0.0f);
	#pragma endregion

	#pragma region Acceleration
	//Acceleration

	#pragma endregion

	#pragma region Walk
	//Walk
	UPROPERTY(VisibleAnywhere, Category = "Walk") float currentTimeBeforeRunning = 0.0f; //Second
	#pragma endregion

	#pragma region Run
	//Run
	UPROPERTY(EditAnywhere, Category = "Run") bool canRun = true;
	#pragma endregion

	#pragma region Sprint
	//Sprint
	UPROPERTY(EditAnywhere, Category = "Sprint") bool canSprint = true;
	UPROPERTY(EditAnywhere, Category = "Sprint") bool isSprinting = false;
	#pragma endregion

	#pragma region Jump
	//Jump
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnJump);
	UPROPERTY(EditAnywhere, Category = "Jump") FOnJump onJump;
	UPROPERTY(EditAnywhere, Category = "Jump") bool canJump = true;
	UPROPERTY(EditAnywhere, Category = "Jump") bool pressedJump = false;
	UPROPERTY(EditAnywhere, Category = "Jump") float jumpKeyHoldTime = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Jump") FVector lastVelocity = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Jump| Help") bool canJumpHelp = true;
	UPROPERTY(EditAnywhere, Category = "Jump| Help") bool useJumpHelp = false;
	#pragma endregion

	#pragma region Crouch/Slide
	//Crouch/Slide
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool canCrouch = true;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool canSlide = true;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool useToggleCrouchSlide = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide") bool useCrouchOrSlide = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide") bool inSlide = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide") bool canUnlimitaedSlide = false;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") float initialCapsulHalfHeight = 55.0f;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerSlideCoolDown;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerSlideDuration;

	UPROPERTY(Editanywhere, Category = "Crouch/Slide| Transition") bool crouchOrSlide = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide| Transition") bool getUp = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide| Transition") bool inTransition = false;
	#pragma endregion

	#pragma region Propulsion
	//Propulsion
	UPROPERTY(EditAnywhere, Category = "Propulsion") bool canPropulse = true;
	UPROPERTY(EditAnywhere, Category = "Propulsion") bool inPropulse = false;
	UPROPERTY(EditAnywhere, Category = "Propulsion") float curveTime = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Propulsion") float zOffset = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Propulsion") FVector propulsionStartForward = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Propulsion") FVector propulsionOnAirStart = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Propulsion") FTimerHandle timerPropulsion;
	#pragma endregion

	#pragma region Agility
	//Agility
	UPROPERTY(EditAnywhere, Category = "Agility") bool canAgility = true;
	UPROPERTY(EditAnywhere, Category = "Agility") bool inAgility = false;
	UPROPERTY(EditAnywhere, Category = "Agility") float rotateSens = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Agility") float agilityCurrentTimer = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Agility") FRotator startAgilityRotation = FRotator(0.0f);
	UPROPERTY(EditAnywhere, Category = "Agility") FRotator endAgilityRotation = FRotator(0.0f);
	UPROPERTY(EditAnywhere, Category = "Agility") FTimerHandle timerAgility;
	UPROPERTY(EditAnywhere, Category = "Agility") FTimerHandle timerAgilityCoolDown;
	#pragma endregion

	#pragma region TreeGravity
	//TreeGravity
	UPROPERTY(EditAnywhere, Category = "TreeGravity") bool canTreeGravity = true;
	UPROPERTY(EditAnywhere, Category = "TreeGravity") bool useTreeGravity = false;
	UPROPERTY(EditAnywhere, Category = "TreeGravity") TObjectPtr<AActor> tree = nullptr;
	#pragma endregion

	#pragma region Brake
	//Brake
	UPROPERTY(EditAnywhere, Category = "Brake") bool canBrake = true;
	UPROPERTY(EditAnywhere, Category = "Brake") bool useBrake = false;
	#pragma endregion

	#pragma region RebondCollision
	//RebondCollision
	UPROPERTY(EditAnywhere, Category = "RebondCollision") bool canRebondCollision = true;
	#pragma endregion

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool inverseXAxisCam = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool inverseYAxisCam = true;

public:

	#pragma region Set
	FORCEINLINE void SetCanMove(bool _canMove) { canMove = _canMove; }
	FORCEINLINE void SetCanRotate(bool _canRotate) { canRotate = _canRotate; }
	FORCEINLINE void SetCanJump(bool _canJump) { canJump = _canJump; }
	FORCEINLINE void SetCanCrouch(bool _canCrouch) { canCrouch = _canCrouch; }
	FORCEINLINE void SetCanSlide(bool _canSlide) { canSlide = _canSlide; }
	FORCEINLINE void SetStateRun(bool _canSlide) { stateRun = _canSlide; }
	FORCEINLINE void SetEnableGravity(bool _enableGravity) { enableGravity = _enableGravity; }
	FORCEINLINE void SetInverseXAxisCam(bool _inverseXAxisCam) { inverseXAxisCam = _inverseXAxisCam; }
	FORCEINLINE void SetInverseYAxisCam(bool _inverseYAxisCam) { inverseYAxisCam = _inverseYAxisCam; }
	FORCEINLINE void SetLastVelocity(FVector _lastVelocity) { lastVelocity = _lastVelocity; }

	#pragma endregion

	#pragma region Get
	FORCEINLINE bool GetCanMove() { return canMove; }
	FORCEINLINE bool GetCanRotate() { return canRotate; }
	FORCEINLINE bool GetCanJump() { return canJump; }
	FORCEINLINE bool GetCanCrouch() { return canCrouch; }
	FORCEINLINE bool GetCanSlide() { return canSlide; }
	FORCEINLINE bool GetInverseXAxisCam() { return inverseXAxisCam; }
	FORCEINLINE bool GetInverseYAxisCam() { return inverseYAxisCam; }
	FORCEINLINE bool GetIsSprinting() { return isSprinting; }
	FORCEINLINE float GetPlayerMaxSpeed() {
		if (dataAsset)
			return dataAsset->maxWalkSpeed;
		return 0;
	}
	FORCEINLINE float GetCurrentTimeBeforeRunning() { return currentTimeBeforeRunning; }
	FORCEINLINE float GetTimeBeforeRunning() {
		if (dataAsset)
			return dataAsset->timeBeforeRunning;
		return 0.f;
	}
	FORCEINLINE FOnJump& GetOnJump() { return onJump; }
	FORCEINLINE FVector GetLastVelocity() { return lastVelocity; }
	FORCEINLINE bool GetInPropulse() { return inPropulse; }
	FORCEINLINE bool GetIsStrpinting() { return isSprinting; }
	#pragma endregion

public:	
	UPlayerPawnMovementComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	//Init
	void Init();

#pragma region Update
	//Update
	void UpdateGravity();
	void DebugVariable(float _deltatime);
	void UpdateMaxSpeed(float _deltatime);
	void UpdateAccelerationAndDecceleration();
	void UpdateSprint();
	void UpdateCrouchSlide(float _deltatime);
	void UpdateSlideInSlope();
	void UpdateLastVelocity();
	//void UpdateTreeGravity();
	void UpdateJump();
	//void RebondCollision();
	void UpdateOrientToMovement();
	void UpdateRotationToTheGround();

#pragma endregion

public:
	//BaseMovement
	void Movement(const FInputActionValue& _value);
	void MovementCompleted();
	//Jump
	void Jumping();
	void StopJumping();

	//Rotation(Camera)
	void YRotate(const FInputActionValue& _value);
	void XRotate(const FInputActionValue& _value);

	//Sprint
	void StartSprint(); // TODO sprint impulsion at the start is bugged
	void StopSprint();

	//Crouch/Slide
	void Crouching();
	void EndCrouching();

	//Agility
	//void StartAgility(const FInputActionValue& _value);
	//void UseAgility();
	//void Agility();
	//void EndCoolDownAgility();


	//Populse
	void EndPropulsion();

	//TreeGravity
	UFUNCTION(BlueprintCallable) void StartTreeGravity(AActor* _tree);

	//Brake
	void StartBrake();
	void EndBrake();

private:
	bool LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug = false);
	bool SphereTrace(TArray<FHitResult>& _result, FVector _start, FVector _end, float _radius, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug = false);

	void EndRotationtoTheGround();

	float GetSlopeAngle(FVector _slopeNormal);

	#pragma region Crouch/Slide
	//Crouch/Slide
	void StartCrouching();
	void StopCrouching();
	void StopSliding();
	bool CanGetUP();
	FVector CalculeFloorInfluence(FVector _floorNormal);
	void SetSlideEnable();
	FVector GetGroundPositionAndPositionForward(bool& _hit, FVector _position, FVector _forward, FVector& _groundOnPosition, FVector& _groundOnForward);
	#pragma endregion

	//Propulse
	void Propulsion();

	//Jump
	void JumpHelp();
	void JumpCheckWallHeight(TObjectPtr<AActor> _wall, FVector _wallImpactPoint);
	bool JumpHelpToCloseToGround();
	FVector JumpCalculeLedgeLoc(TObjectPtr<AActor> _wall, float _height, FVector _wallImpactPoint);

};
