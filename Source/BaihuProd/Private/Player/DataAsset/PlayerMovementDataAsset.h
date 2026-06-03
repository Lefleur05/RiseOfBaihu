// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerMovementDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UPlayerMovementDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	#pragma region Debug
	UPROPERTY(EditAnywhere, Category = "Debug") bool showDebugCurrentMovement = false;
	UPROPERTY(EditAnywhere, Category = "Debug") bool showDebugCurrentSpeed = true;
	UPROPERTY(EditAnywhere, Category = "Debug") bool showDebugCurrentDeceleration = true;
	UPROPERTY(EditAnywhere, Category = "Debug") bool showDebugCurrentAcceleration = true;
	UPROPERTY(EditAnywhere, Category = "Debug") bool showDebugCurrentMaxWalkSpeed = true;
	#pragma endregion

	#pragma region General_Settings
	//UPROPERTY(EditAnywhere, Category = "Settings|General") float walkDecceleration = 8000.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|General", meta = (ToolTip = "Movement control when falling")) float airControl = 0.75f;
	UPROPERTY(EditAnywhere, Category = "Settings|General",
		meta = (ToolTip = "if true, the character pivots with the movement. If false, the character always turns their back to the camera"))
		bool orientToMovement = true;
	UPROPERTY(EditAnywhere, Category = "Settings|General", meta = (ToolTip = "Rotational resistance curve based on the player's current speed")) TObjectPtr<UCurveFloat> curveSpeedRotationResistance = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Settings|General") float groundFriction = 0.0f; //The default setting is 2, but if you want to slide it, it must be set to 0.
	UPROPERTY(EditAnywhere, Category = "Settings|General") TArray<TEnumAsByte<EObjectTypeQuery>> groundLayer;
	#pragma endregion

	#pragma region Acceleration
	//Acceleration
	UPROPERTY(EditAnywhere, Category = "Settings|Acceleration", meta = (ToolTip = "The player's acceleration curve")) TObjectPtr<UCurveFloat> accelerationOnSpeedCurve = nullptr;
	#pragma endregion

	#pragma region Walk
	//Walk
	UPROPERTY(EditAnywhere, Category = "Settings|Walk", meta = (ToolTip = "If this is true, the player can switch from walking to running in mid-air"))bool canSwitchInAir = false;
	UPROPERTY(EditAnywhere, Category = "Settings|Walk", meta = (ToolTip = "The max speed for the walk state")) float maxWalkSpeed = 600.0f; // 600.0f
	UPROPERTY(EditAnywhere, Category = "Settings|Walk", meta = (ToolTip = "Min speed for begin to switch from walking to running"))float minWalkSpeedForStartSwitch = 500.0f; // 500.0f
	UPROPERTY(EditAnywhere, Category = "Settings|Walk", meta = (ToolTip = "Time for switch from walking to running")) float timeBeforeRunning = 2.0f; //Second
	#pragma endregion

	#pragma region Run
	//Run
	UPROPERTY(EditAnywhere, Category = "Settings|Run", meta = (ToolTip = "The max speed for the run state")) float maxRunSpeed = 2000.0f;//1500.0f
	#pragma endregion

	#pragma region Sprint
	//Sprint
	UPROPERTY(EditAnywhere, Category = "Settings|Sprint", meta = (ToolTip = "The max speed for the sprint state")) float maxSprintSpeed = 3000.0f; // 2500.0f
	UPROPERTY(EditAnywhere, Category = "Settings|Sprint", meta = (ToolTip = "Power of the impulse at the start of the sprint")) float sprintStartPower = 1000.0f; // 600.0f
	UPROPERTY(EditAnywhere, Category = "Settings|Sprint", meta = (ToolTip = "Camera resistance when sprinting")) float CamResistance = 0.15; // 600.0f
	UPROPERTY(EditAnywhere, Category = "Settings|Sprint", meta = (ToolTip = "If this is true, the player can move sideways while sprinting")) bool canMoveLeftRight = true;
	#pragma endregion

	#pragma region Jump
	//Jump
	UPROPERTY(EditAnywhere, Category = "Settings|Jump", meta = (ToolTip = "Jump Power")) float jumpZVelocity = 550.0f;
	//Jump on Speed
	//UPROPERTY(EditAnywhere, Category = "Settings|Jump", meta = (ToolTip = "if true, use jumpZVelocityCurve for the jump power, if false use jumpZVelocity")) bool useCurveForJumpZVelocity = true;
	//UPROPERTY(EditAnywhere, Category = "Settings|Jump", meta = (ToolTip = "Jump Power with curve")) TObjectPtr<UCurveFloat> jumpZVelocityCurve = nullptr;

	UPROPERTY(EditAnywhere, Category = "Settings|Jump", meta = (ToolTip = "Jump hold limit (the longer you hold, the higher the jump)")) float jumpMaxHoldTime = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help", meta = (ToolTip = "Limit for a failed jump without consequences")) float recoveryDistanceMin = 30.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help", meta = (ToolTip = "Limit for a failed jump with just a slight slowdown")) float recoveryDistanceMax = 50.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help", meta = (ToolTip = "Speed to lose with recoveryDistanceMax")) float looseSpeedFactor = 0.3f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help") float offsetZJumpHelp = 35.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help") float sizeDetectionGround = 75.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Jump| Help") float sizeDetectionWall = 90.0f;
	#pragma endregion

	#pragma region Crouch/Slide
	//Crouch/Slide
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "")) bool rotateWithTheSlope = true;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "The max speed for the crouch state")) float maxCrouchSpeed = 300.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "The max speed for the slide state")) float maxSlideSpeed = 3500.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Deceleration when sliding")) float slideDeceleration = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Rotation speed to follow the slope")) float slideSlopeRotationTransitionSpeed = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Capsule Size in Crouch")) float crouchCapsuleHalfHeight = 1.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "CoolDown for use slide again, in Second (start at the end of the slide)")) float slideCoolDown = 0.5f;//second
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Maximum usage time of the slide, in Second")) float slideDuration = 2.0f;//second
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Minimum degree of inclination for using the slide indefinitely")) float minDegreForUnlimitedSlide = 10.0f;// Degre
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide", meta = (ToolTip = "Player rotation speed when sliding")) float speedSlideMovement = 50.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide| Transition",
			meta = (ToolTip = "Minimum speed required to slide. If the current speed is lower, the player automatically switches to a crouching position"))
		float minSpeedToSwitchSlideToCrouch = 600.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide| Transition",
			meta = (ToolTip = "Transition speed between the initial capsule size and its crouch/slide size"))
		float speedLerpCrouchSlide = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide| Transition| Check",
			meta = (ToolTip = "Type of collision between objects that can prevent players from getting up")) 
		TArray<TEnumAsByte<EObjectTypeQuery>> objectCanGetUpLayer;
	UPROPERTY(EditAnywhere, Category = "Settings|Crouch/Slide| Transition| Check",
		meta = (ToolTip = "Box size that ensures no objects can prevent players from standing up"))
		FVector boxCanGetUpSize = FVector(10.0f);
	#pragma endregion

	#pragma region Propulsion
	//Propulsion
	/*UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "If true, in order to propulse the player, he must be stationary.")) bool needToBeStopped = true;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Scale of The Propulsion")) float propulsionPower = 650.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Total distance to be covered during propulsion")) float distancePropulsion = 1000.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Propulsion trajectory")) TObjectPtr<UCurveFloat> curveJumpPropulsion = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion", meta = (ToolTip = "Distance curve")) TObjectPtr<UCurveFloat> curveDistancePropulsion = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings|Propulsion",
		meta = (ToolTip = "Type of collision between objects that can prevent players from propelling themselves forward."))
		TArray<TEnumAsByte<EObjectTypeQuery>> objectCanBlockPropulseLayer;*/
	#pragma endregion

	#pragma region Agility
	//Agility
	/*UPROPERTY(EditAnywhere, Category = "Settings|Agility", BlueprintReadWrite) float agilityCoolDown = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility", BlueprintReadWrite) float agilityMaxTime = 2.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility") float agilityTimeDilatation = 0.3f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility") float agilityAngle = 90.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|Agility") float agilitySpeed = 5.0f;// divide by 100.0f*/
	#pragma endregion

	#pragma region TreeGravity
	//TreeGravity
	UPROPERTY(EditAnywhere, Category = "Settings|TreeGravity") float checkGravityDistance = -1000.0f;
	UPROPERTY(EditAnywhere, Category = "Settings|TreeGravity", meta = (ToolTip = "Type of collision of the tree")) TArray<TEnumAsByte<EObjectTypeQuery>> treeGravityLayer; // Dragon
	#pragma endregion

	#pragma region Decceleration
	//Decceleration
	UPROPERTY(EditAnywhere, Category = "Settings|Decceleration", meta = (ToolTip = "The player's deceleration curve")) TObjectPtr<UCurveFloat> curveDecelerationOnSpeed = nullptr;
	#pragma endregion

	#pragma region Brake
	//Brake
	UPROPERTY(EditAnywhere, Category = "Settings|Brake", meta = (ToolTip = "Brake Power")) float brakePower = 16000.0f;
	#pragma endregion

	#pragma region RebondCollision
	//RebondCollision
	UPROPERTY(EditAnywhere, Category = "Settings| RebondCollision", meta = (ToolTip = "The power of bounce")) float rebondCollisionPower = 250.0f;
	UPROPERTY(EditAnywhere, Category = "Settings| RebondCollision", meta = (ToolTip = "Box size detection")) FVector rebondCollisionBoxExtent = FVector(70.0f, 25.0f, 25.0f);
	UPROPERTY(EditAnywhere, Category = "Settings| RebondCollision", meta = (ToolTip = "Box position based on the player ")) FVector rebondCollisionBoxLocalPosition = FVector(0.0f, 0.0f, 30.0f);
	UPROPERTY(EditAnywhere, Category = "Settings| RebondCollision|Debug", meta = (ToolTip = "if True, display box detection")) bool showDebugRebondCollision = true;
	#pragma endregion

	#pragma region AirControl
	UPROPERTY(EditAnywhere, Category = "Settings| AirControl", 
		meta = (ToolTip = "If true, use custom air control. If false, use Unreal air control. Caution at startup: if UseCustomAirControl is true, set Unreal air control to 0.0f."))
		bool useCustomAirControl = true;
	UPROPERTY(EditAnywhere, Category = "Settings| AirControl", meta = (ToolTip = "AirControl power curve relative to player speed")) TObjectPtr<UCurveFloat> curveAirControllPower = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings| AirControl", meta = (ToolTip = "AirControl power if the player does not have curveAirControllSpeed")) float airControllPower = 250.0f;
	UPROPERTY(EditAnywhere, Category = "Settings| AirControl", meta = (ToolTip = "AirControl power if the player is in Hook")) float airControllPowerInHook = 250.0f;
	#pragma endregion

};
