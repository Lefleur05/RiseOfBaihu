// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include <EnhancedInputLibrary.h>
#include <GameFramework/CharacterMovementComponent.h>
#include "Player/DataAsset/PlayerMovementDataAsset.h"
#include "PlayerMovementComponent.generated.h"

USTRUCT() struct FState
{
	GENERATED_BODY()

	//FTimerHandle run;
};

enum EStateBaihu : int32;
class APlayerCharacter;
class AGravityTree;
class UNiagaraSystem;
class UNiagaraComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UPlayerMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnJump);
	UPROPERTY(BlueprintAssignable)FOnJump onJump; 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnJumpCalled);
	FOnJumpCalled onJumpCalled;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartCrouch);
	UPROPERTY(BlueprintAssignable)FOnStartCrouch onStartCrouch;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndCrouch);
	UPROPERTY(BlueprintAssignable)FOnEndCrouch onEndCrouch;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMoveLeft);
	FOnMoveLeft onMoveLeft;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMoveRight);
	FOnMoveRight onMoveRight;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSprint);
	UPROPERTY(BlueprintAssignable)FOnSprint onSprint;

	UPROPERTY(EditAnywhere) TObjectPtr<UPlayerMovementDataAsset> dataAsset = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;

	UPROPERTY(EditAnywhere) FVector startDashVelocity;

	#pragma region Movement
	UPROPERTY(EditAnywhere) FState state;

	UPROPERTY(EditAnywhere) bool canMove = true;
	UPROPERTY(EditAnywhere) bool canRotate = true;
	UPROPERTY(EditAnywhere) bool haveSpeedResistance = true;
	UPROPERTY(EditAnywhere) float checkTurnBack = -0.75f; // limit to know if one turns back
	UPROPERTY() float speed = 100.0f;

	UPROPERTY(EditAnywhere) bool stateRun = false;
	UPROPERTY(EditAnywhere) bool stateWalk = false;
	UPROPERTY(EditAnywhere) bool stateStomp = false;
	UPROPERTY(EditAnywhere) bool stateSprint = false;
	UPROPERTY(EditAnywhere) bool stateIdle = false;

	UPROPERTY(EditAnywhere) bool useCustomAirControl = true;

	UPROPERTY(EditAnywhere) float currentSpeedLevel = 0.0f;

	UPROPERTY(EditAnywhere) FVector2D movementInput = FVector2D(0.0f);

	#pragma endregion

	#pragma region Acceleration
	//Acceleration
	//UPROPERTY(EditAnywhere, Category = "Acceleration") TObjectPtr<UCurveFloat> accelerationOnSpeedCurve = nullptr;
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
	UPROPERTY(EditAnywhere, Category = "Sprint") bool useToggleSprint = false;
	UPROPERTY(EditAnywhere, Category = "Sprint") bool canDrift = true;
	UPROPERTY(EditAnywhere, Category = "Sprint") float driftStrength = 2.0f;
	#pragma endregion

	#pragma region Jump
	//Jump
	
	UPROPERTY(EditAnywhere, Category = "Jump") bool canJump = true;
	UPROPERTY(EditAnywhere, Category = "Jump") FVector lastVelocity = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "Jump| Help") bool canJumpHelp = true;
	UPROPERTY(EditAnywhere, Category = "Jump| Help") bool useJumpHelp = false;
	#pragma endregion

	#pragma region Crouch/Slide
	//Crouch/Slide
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool canCrouch = true;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool canSlide = true;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") bool useToggleCrouchSlide = false;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crouch/Slide") bool useCrouchOrSlide = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crouch/Slide") bool inSlide = false;
private:
	UPROPERTY(Editanywhere, Category = "Crouch/Slide") bool canUnlimitaedSlide = false;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") float initialCapsulHalfHeight = 88.0f;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") float inSlideRotationSpeed = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") float maxDegreForInfinitSlide = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerSlideCoolDown;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerSlideDuration;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerTransitionStandingCrouch;
	UPROPERTY(EditAnywhere, Category = "Crouch/Slide") FTimerHandle timerCanNotGetUp;

	UPROPERTY(Editanywhere, Category = "Crouch/Slide| Transition") bool infiniteSlide = false;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide| Transition") bool getUp = false;

	UPROPERTY(Editanywhere, Category = "Crouch/Slide| FX") bool useSlideFX = true;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide| FX") TObjectPtr<UNiagaraSystem> slideFX = nullptr;
	UPROPERTY(Editanywhere, Category = "Crouch/Slide| FX") TObjectPtr<UNiagaraComponent> currentSlideFX;
	#pragma endregion

	#pragma region TreeGravity
	//TreeGravity
	UPROPERTY(EditAnywhere, Category = "TreeGravity") bool canTreeGravity = true;
	UPROPERTY(EditAnywhere, Category = "TreeGravity") bool useTreeGravity = false;
	UPROPERTY(EditAnywhere, Category = "TreeGravity") TObjectPtr<AGravityTree> tree = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "TreeGravity") FVector newGravityDirection = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, Category = "TreeGravity") float xValue = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "TreeGravity") float yawGravity = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "TreeGravity") float pitchGravity = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "TreeGravity") float rollGravity = 0.0f;
	UPROPERTY(EditAnywhere, Category = "TreeGravity") float pitchScale = 70.0f;

	#pragma endregion

	#pragma region Brake
	//Brake
	UPROPERTY(EditAnywhere, Category = "Brake") bool canBrake = true;
	UPROPERTY(EditAnywhere, Category = "Brake") bool useBrake = false;
	#pragma endregion

	#pragma region RebondCollision
	//RebondCollision
	UPROPERTY(EditAnywhere, Category = "RebondCollision") bool canRebondCollision = true;
	UPROPERTY(EditAnywhere, Category = "RebondCollision") bool hitWall = false;
	UPROPERTY(EditAnywhere, Category = "RebondCollision")FVector lastValidPos = FVector(0.0f);
	UPROPERTY(EditAnywhere, Category = "RebondCollision")FRotator lastValidRot = FRotator(0.0f);
	UPROPERTY(EditAnywhere, Category = "RebondCollision")float restitution = 0.5f;
	UPROPERTY(EditAnywhere, Category = "RebondCollision")TEnumAsByte<EObjectTypeQuery> objectType;

	#pragma endregion

	#pragma region CameraSensitivity
	UPROPERTY(EditAnywhere, Category = "Camera Sensitivity") float xSensitivity = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Camera Sensitivity") float ySensitivity = 1.0f;

	#pragma endregion

	UPROPERTY(EditAnywhere, Category = "RotateToTheGround")TArray<TEnumAsByte<EObjectTypeQuery>> rotateToTheGroundLayer;
	UPROPERTY(EditAnywhere, Category = "RotateToTheGround")float rotationToTheGroundSpeed = 100.0f;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool inverseXAxisCam = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool inverseYAxisCam = false;

public:

	#pragma region Set
	FORCEINLINE void SetCanMove(bool _canMove) { canMove = _canMove; }
	FORCEINLINE void SetCanRotate(bool _canRotate) { canRotate = _canRotate; }
	FORCEINLINE void SetCanJump(bool _canJump) { canJump = _canJump; }
	FORCEINLINE void SetCanCrouch(bool _canCrouch) { canCrouch = _canCrouch; }
	FORCEINLINE void SetCanSlide(bool _canSlide) { canSlide = _canSlide; }
	FORCEINLINE void SetStateRun(bool _canSlide) { stateRun = _canSlide; }
	FORCEINLINE void SetInverseXAxisCam(bool _inverseXAxisCam) { inverseXAxisCam = _inverseXAxisCam; }
	FORCEINLINE void SetInverseYAxisCam(bool _inverseYAxisCam) { inverseYAxisCam = _inverseYAxisCam; }
	FORCEINLINE void SetLastVelocity(FVector _lastVelocity) { lastVelocity = _lastVelocity; }
	FORCEINLINE void SetCanRebondCollision(bool _value) { canRebondCollision = _value; }
	UFUNCTION(BlueprintCallable) FORCEINLINE void SetUseToggleSprint(const bool& _value) { useToggleSprint = _value; }
	UFUNCTION(BlueprintCallable) FORCEINLINE void SetUseToggleCrouchSlide(const bool& _value) { useToggleCrouchSlide = _value; }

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
	FORCEINLINE bool GetInSlide() { return inSlide; }
	UFUNCTION(BlueprintCallable) bool GetUseBrake() { return useBrake; }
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
	FOnJumpCalled& GetOnJumpCalled() { return onJumpCalled; }
	FOnStartCrouch& OnStartCrouch() { return onStartCrouch; }
	FOnEndCrouch& OnEndCrouch() { return onEndCrouch; }
	FOnMoveLeft& OnMoveLeft() { return onMoveLeft; }
	FOnMoveRight& OnMoveRight() { return onMoveRight; }
	FOnSprint& OnSprint() { return onSprint; }
	FORCEINLINE FVector GetLastVelocity() { return lastVelocity; }
	//FORCEINLINE bool GetInPropulse() { return inPropulse; }
	FORCEINLINE bool GetIsStrpinting() { return isSprinting; }
	FORCEINLINE bool GetUseTreeGravity() { return useTreeGravity; }
	FORCEINLINE bool GetUseCrouchOrSlide() { return useCrouchOrSlide; }
	FORCEINLINE TObjectPtr <UPlayerMovementDataAsset> GetDataAsset() { if (!dataAsset)return nullptr; return dataAsset; }
	//FORCEINLINE bool GetInAgility() { return inAgility; }
	#pragma endregion

public:
	UPlayerMovementComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);


private:
	
	//Init
	void Init();

	#pragma region Tick
	//Update
	void DebugVariable(float _deltatime);
	/// <summary>
	/// Update the max velocity, in the max walk speed wait atime before switch to max run speed, and switch to max sprint speed if the sprint input is triggered
	/// </summary>
	/// <param name="_deltatime"></param>
	void UpdateMaxSpeed(float _deltatime);
	/// <summary>
	/// Update the acceleration and decceleration with the current speed and spline
	/// </summary>
	void UpdateAccelerationAndDecceleration();
	/// <summary>
	/// Shift to max walk speed if the current speed is lower than
	/// </summary>
	void UpdateSprint();
	/// <summary>
	/// Update the speed of the player in relation the slope of the ground 
	/// </summary>
	void UpdateSlideInSlope();
	/// <summary>
	/// Update LastVelocity, the last speed when the player is not using any abilities (Dash, Stomp, etc.)
	/// </summary>
	void UpdateLastVelocity();
	/// <summary>
	/// Update the current gravity direction in relation to the player and the tree
	/// </summary>
	void UpdateTreeGravity();
	/// <summary>
	///Update for jump Help, check if the player is on the ground, otherwise perform the check for jump Help
	/// </summary>
	void UpdateJump();
	/// <summary>
	/// Check whether the boxtrace has touched an object too closely. If so, launch the player in the opposite direction.
	/// </summary>
	void RebondCollision();
	/// <summary>
	/// Update player rotation relative to player
	/// </summary>
	void UpdateRotationToTheGround();
	/// <summary>
	/// This happens when the player's speed exceeds the maximum speed
	/// </summary>
	void UpdateDriftAfterSprint();
	#pragma endregion

public:
	//BaseMovement
	/// <summary>
	/// Player Movement, This fonction is call when the movement input are triggered(pressed)
	/// </summary>
	/// <param name="_value"></param>
	void Movement(const FInputActionValue& _value);
	/// <summary>
	/// End Movement, This fonction is call when the movement input are completed(released)
	/// </summary>
	void MovementCompleted();
	/// <summary>
	/// In Slide Player Movement, This fonction is call when the movement input are triggered(pressed)
	/// </summary>
	void InSlideMovement(const FInputActionValue& _value);
	/// <summary>
	/// Jump, This fonction is call when the jump input are started (the first tick of pressed)
	/// </summary>
	void Jumping();
	///Jump on Speed
	/// <summary>
	/// Update the jump power with the current speed and curve
	/// </summary>
	//void UpdateJumpPower();
	/// <summary>
	/// Rotate the player on the Y axis, This fonction is call when the jump input are started (the first tick of pressed)
	/// </summary>
	/// <param name="_value"></param>
	void YRotate(const FInputActionValue& _value);
	/// <summary>
	/// Rotate the player on the X axis, This fonction is call when the jump input are started (the first tick of pressed)
	/// </summary>
	/// <param name="_value"></param>
	void XRotate(const FInputActionValue& _value);
	/// <summary>
	/// Movement for the GPE: Goat Mini Game, This fonction is call when the movement input are started (the first tick of pressed)
	/// </summary>
	/// <param name="_value"></param>
	void SingleCallMove(const FInputActionValue& _value);
	/// <summary>
	/// Custom Air Control, call in the fonction Movement
	/// </summary>
	/// <param name="_move"></param>
	void AirControlleCustom(const FVector& _move);

	//Sprint
	/// <summary>
	/// Begin the sprint Movement, This fonction is call when the sprint input are started (the first tick of pressed)
	/// </summary>
	void StartSprint();
	/// <summary>
	///This fonction is call when the sprint input are triggered(pressed)
	/// </summary>
	void TriggeredSprint();
	/// <summary>
	/// End the sprint Movement, This fonction is call when the sprint input are completed(released)
	/// </summary>
	void StopSprint();

	//Crouch/Slide
	/// <summary>
	/// Begin the crouch or slide with the option for Toggle (Call the fonction StartCrouching or StopCrouching), This fonction is call when the crouch/Slide input are started (the first tick of pressed) 
	/// </summary>
	void Crouching();
	/// <summary>
	///  End the crouch or slide with the option for Toggle(Call the fonction StartCrouching or nothing), This fonction is call when the crouch/Slide input are completed(released)
	/// </summary>
	void EndCrouching();

	//TreeGravity
	/// <summary>
	/// Begin the tree gravity, This fonction is call when the player interact with the tree when is activate
	/// </summary>
	/// <param name="_tree"></param>
	UFUNCTION(BlueprintCallable) void StartTreeGravity(AGravityTree* _tree);

	UFUNCTION(BlueprintCallable) void EndTreeGravity();

	//Brake
	/// <summary>
	/// Brake the player, This fonction is call when the brake input are started (the first tick of pressed)
	/// </summary>
	void StartBrake();
	/// <summary>
	/// Stop braking the player, This fonction is call when the brake input are completed(released)
	/// </summary>
	void EndBrake();

private:
	bool LineTrace(FHitResult& _result, FVector _start, FVector _end, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug = false);
	bool SphereTrace(TArray<FHitResult>& _result, FVector _start, FVector _end, float _radius, TArray<TEnumAsByte<EObjectTypeQuery>> _layer, bool _perssitantDebug = false);

	#pragma region Crouch/Slide
	//Crouch/Slide
	/// <summary>
	/// Begin the crouch or slide
	/// </summary>
	void StartCrouching();
	/// <summary>
	/// Transition from crouching to standing, and if the speed is high enough, transition from crouching to sliding and call UpdateSlideInSlope
	/// </summary>
	/// <param name="_deltatime"></param>
	void TransitionStandingCrouch();
public:
	/// <summary>
	/// End the crouch or slide
	/// </summary>
	UFUNCTION(BlueprintCallable) void StopCrouching();
private:
	/// <summary>
	///  End the slide
	/// </summary>
	void StopSliding();
	/// <summary>
	/// This function checks whether there is an object above the player and return true if there is none.
	/// </summary>
	/// <returns></returns>
	bool CanGetUP();
	/// <summary>
	/// 
	/// </summary>
	/// <param name="_floorNormal"></param>
	/// <returns></returns>
	FVector CalculeFloorInfluence(FVector _floorNormal);
	void SetSlideEnable();
	FVector GetGroundPositionAndPositionForward(bool& _hit, FVector _position, FVector _forward, FVector& _groundOnPosition, FVector& _groundOnForward);
	FVector GetNormalOfTheGround();
	FVector GetNormalOfTheGround(float& _slopeDegre);
	#pragma endregion


	//Jump
	void JumpHelp();
	void JumpCheckWallHeight(TObjectPtr<AActor> _wall, FVector _wallImpactPoint);
	bool JumpHelpToCloseToGround();
	FVector JumpCalculeLedgeLoc(TObjectPtr<AActor> _wall, float _height, FVector _wallImpactPoint);

	FVector VectorAgility();

	void EndRotationtoTheGround();

	float GetSlopeAngle(FVector _slopeNormal);

	FVector SpeedRotationResistance(const FVector& _move);

public:
	TEnumAsByte<EStateBaihu> AnalyseStateBySpeed();

	UFUNCTION(BlueprintCallable) void SetXSensitivity(float _value);
	UFUNCTION(BlueprintCallable) void SetYSensitivity(float _value);
};
