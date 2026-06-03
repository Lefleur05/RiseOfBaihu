// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerCharacter.h"
#include <EnhancedInputSubsystems.h>
#include "EnhancedInputComponent.h"
#include "Camera/CameraPlayerComponent.h"
#include <Utility.h>
#include <Kismet/KismetSystemLibrary.h>
#include "Blueprint/UserWidget.h" 
#include "IA/InteractableInterface.h"
#include "Player/Component/HookComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "Component/LifeComponent.h"
#include <Kismet/GameplayStatics.h>
#include "Player/Component/ShieldComponent.h"



USpringArmComponent* APlayerCharacter::GetSpringArm()
{
	return springArm;
}

// Sets default values
APlayerCharacter::APlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UPlayerMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;



	springArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	//camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	cameraParams = CreateDefaultSubobject<UCameraPlayerComponent>("CameraParams");
	//movement = CreateDefaultSubobject<UPlayerMovementComponent>("Movement");
	hookComponent = CreateDefaultSubobject<UHookComponent>(TEXT("HookComponent"));
	dashComponent = CreateDefaultSubobject<UDashComponent>(TEXT("DashComponent"));
	stompComponent = CreateDefaultSubobject<UStompComponent>(TEXT("StompComponent"));
	agilityComponent = CreateDefaultSubobject<UAgilityComponent>(TEXT("AgilityComponent"));
	propulsionComponent = CreateDefaultSubobject<UPropulsionComponent>(TEXT("PropulsionComponent"));
	lifeComponent = CreateDefaultSubobject<ULifeComponent>("LifeComponent");
	postProcessComponent = CreateDefaultSubobject<UPostProcessComponent>("SpeedLinePostProcessComponent");
	//speedLineNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("SpeedLineNiagaraComponent");
	shieldComponent = CreateDefaultSubobject<UShieldComponent>("ShieldComponent");
	//bodyCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("bodyCollision"));

	springArm->SetupAttachment(RootComponent);
	postProcessComponent->SetupAttachment(RootComponent);
	//speedLineNiagaraComponent->SetupAttachment(RootComponent);
	//speedLineParticuleComponent->SetupAttachment(RootComponent);
	//bodyCollision->SetupAttachment(RootComponent);
	//camera->SetupAttachment(springArm);
	//AddOwnedComponent(movement);
	AddOwnedComponent(hookComponent);
	AddOwnedComponent(dashComponent);
	AddOwnedComponent(stompComponent);
	AddOwnedComponent(agilityComponent);
	AddOwnedComponent(propulsionComponent);
	AddOwnedComponent(lifeComponent);
	AddOwnedComponent(shieldComponent);
	//GetMesh()->SetupAttachment(bodyCollision);

	movement = Cast<UPlayerMovementComponent>(GetCharacterMovement());
	if (!movement) LOG_CUSTOM("No movement Component", Red);

	if (!cameraParams)return;
	cameraParams->SetupAttachment(springArm);
	AddOwnedComponent(cameraParams);
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!movement) LOG_CUSTOM("No movement Component", Red);

	if(GetCapsuleComponent())
		GetCapsuleComponent()->SetSimulatePhysics(false);

	if (!dataAsset)return;

	if (ULocalPlayer* _localPlayer = Cast<ULocalPlayer>(GetWorld()->GetFirstLocalPlayerFromController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* _inputSystem = _localPlayer->GetSubsystem< UEnhancedInputLocalPlayerSubsystem>())
		{
			FModifyContextOptions _options;
			_options.bIgnoreAllPressedKeysUntilRelease = true;
			_options.bForceImmediately = false;
			_options.bNotifyUserSettings = true;
			_inputSystem->AddMappingContext(dataAsset->mapping, 0, _options);
			UKismetSystemLibrary::PrintString(GetWorld(), "APlayerCharacter::BeginPlay -> AddMappingContext ");

		}
	}

	UpdatePostProcess();
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!dataAsset)
		LOG_CUSTOM("Missing DataAsset", Red);
	UpdatePostProcess();
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (!dataAsset)return;

	if (!movement) LOG_CUSTOM("No movement Component", Red);

	UEnhancedInputComponent* _input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	//_input->BindAction(dataAsset->moveAction, ETriggerEvent::Completed, this, &APlayerCharacter::IdleState);
	_input->BindAction(dataAsset->jumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	_input->BindAction(dataAsset->pauseAction, ETriggerEvent::Started, this, &APlayerCharacter::OpenPauseMenu);
	_input->BindAction(dataAsset->interactAction, ETriggerEvent::Started, this, &APlayerCharacter::Interact);
	//_input->BindAction(inventoryAction, ETriggerEvent::Triggered, this, &UPlayerMovmentComponent::OpenInventoryMenu);

	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerMovementComponent::Movement);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Completed, movement.Get(), &UPlayerMovementComponent::MovementCompleted);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Started, movement.Get(), &UPlayerMovementComponent::SingleCallMove);

	_input->BindAction(dataAsset->jumpAction, ETriggerEvent::Started, movement.Get(), &UPlayerMovementComponent::Jumping);
	_input->BindAction(dataAsset->XlookAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerMovementComponent::XRotate);
	_input->BindAction(dataAsset->XlookAction, ETriggerEvent::Triggered, cameraParams.Get(), &UCameraPlayerComponent::ResetIdleState);
	_input->BindAction(dataAsset->YlookAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerMovementComponent::YRotate);
	_input->BindAction(dataAsset->YlookAction, ETriggerEvent::Triggered, cameraParams.Get(), &UCameraPlayerComponent::ResetIdleState);
	_input->BindAction(dataAsset->sprintAction, ETriggerEvent::Started, movement.Get(), &UPlayerMovementComponent::StartSprint);
	_input->BindAction(dataAsset->sprintAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerMovementComponent::TriggeredSprint);
	_input->BindAction(dataAsset->sprintAction, ETriggerEvent::Completed, movement.Get(), &UPlayerMovementComponent::StopSprint);
	_input->BindAction(dataAsset->crouchSlideAction, ETriggerEvent::Started, movement.Get(), &UPlayerMovementComponent::Crouching);
	_input->BindAction(dataAsset->crouchSlideAction, ETriggerEvent::Completed, movement.Get(), &UPlayerMovementComponent::EndCrouching);
	_input->BindAction(dataAsset->brakeAction, ETriggerEvent::Started, movement.Get(), &UPlayerMovementComponent::StartBrake);
	_input->BindAction(dataAsset->brakeAction, ETriggerEvent::Completed, movement.Get(), &UPlayerMovementComponent::EndBrake);

	_input->BindAction(dataAsset->stompAction, ETriggerEvent::Started, stompComponent.Get(), &UStompComponent::StartStomp);
	_input->BindAction(dataAsset->dashAction, ETriggerEvent::Started, dashComponent.Get(), &UDashComponent::StartDash);
	_input->BindAction(dataAsset->hookAction, ETriggerEvent::Triggered, hookComponent.Get(), &UHookComponent::StartHookPressed);
	_input->BindAction(dataAsset->hookAction, ETriggerEvent::Completed, hookComponent.Get(), &UHookComponent::OnHookRelease);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Started, hookComponent.Get(), &UHookComponent::StartMoveOnSwing);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Completed, hookComponent.Get(), &UHookComponent::EndMoveOnSwing);
	_input->BindAction(dataAsset->agilityAction, ETriggerEvent::Started, agilityComponent.Get(), &UAgilityComponent::StartAgility);
	_input->BindAction(dataAsset->agilityAction, ETriggerEvent::Completed, agilityComponent.Get(), &UAgilityComponent::EndAgility);
	_input->BindAction(dataAsset->propulsionAction, ETriggerEvent::Started, propulsionComponent.Get(), &UPropulsionComponent::StartPropulse);
	//_input->BindAction(dataAsset->shieldAction, ETriggerEvent::Started, shieldComponent.Get(), &UShieldComponent::StartShield); // StartShield is in Interact for not doing both when a interact object is in range

	_input->BindAction(dataAsset->resetCameraAction, ETriggerEvent::Started, cameraParams.Get(), &UCameraPlayerComponent::ResetCameraLoc);
	_input->BindAction(dataAsset->focusAction, ETriggerEvent::Started, cameraParams.Get(), &UCameraPlayerComponent::StartFocus);

	//float _castF = Cast<float>(dataAsset->YlookAction->ValueType);
	//UKismetSystemLibrary::PrintString(GetWorld(), "AEntityPlayer::SetupPlayerInputComponent");
}

void APlayerCharacter::EndAllAction()
{
	if (movement) {
		movement->EndBrake();
		//movement->UseAgility();
		movement->StopSprint();
		movement->EndCrouching();
	}
	if (hookComponent)
		hookComponent->OnHookRelease();
	if (agilityComponent)
		agilityComponent->EndAgility();
}

void APlayerCharacter::UpdatePostProcess()
{
	if (!dataAsset)return;
	if (!postProcessComponent || !movement)return;
	if (!movement->GetDataAsset())return;

	_blendables = postProcessComponent->Settings.WeightedBlendables;
	const int& _size = _blendables.Array.Num();
	if (_blendables.Array.Num() <= 0.0f)return;

	TObjectPtr<UMaterial> _material = Cast<UMaterial>(_blendables.Array[0].Object);
	if (!_material)return;
	_dynamicMaterial = UMaterialInstanceDynamic::Create(_material, this);
	if (!_dynamicMaterial)return;


	if (usePosProcessForSpeedLine)
		UpdateSpeedLinePostProcess();
	UpdateAgilityPostProcess();

	if (_blendables.Array.Num() > 1.0f)
		postProcessComponent->Settings.RemoveBlendable(_blendables.Array[1.0f].Object);
	postProcessComponent->AddOrUpdateBlendable(_dynamicMaterial, 1.0f);
}

//void APlayerCharacter::UpdateSpeedLineParticule()
//{
//	// With Niagara
//	if (!dataAsset)return;
//	if (!movement)
//	{
//		LOG("SpeedLine");
//		return;
//	}
//	if (!movement->GetDataAsset())return;
//	if (movement->Velocity.Length() <= dataAsset->minSpeedDisplaySpeedLine)
//	{
//		if (!speedLineNiagaraIsActivate)
//			return;
//		speedLineNiagaraComponent->SetVariableVec2(dataAsset->maxScaleNameVariable, FVector2D(0.0f, 0.0f));
//		speedLineNiagaraComponent->SetVariableVec2(dataAsset->minScaleNameVariable, FVector2D(0.0f, 0.0f));
//		speedLineNiagaraIsActivate = false;
//		return;
//	}
//	speedLineNiagaraIsActivate = true;
//
//	speedLineNiagaraComponent->SetWorldRotation(FQuat::Identity);
//
//	float _currentSpeedOnMaxSpeed = movement->Velocity.Length() / movement->GetDataAsset()->maxSprintSpeed;
//	FVector2D _currentMaxScaleLine = _currentSpeedOnMaxSpeed * dataAsset->maxSpeedLineScale;
//	FVector2D _currentMinScaleLine = _currentSpeedOnMaxSpeed * dataAsset->minSpeedLineScale;
//
//	speedLineNiagaraComponent->SetVariableVec2(dataAsset->maxScaleNameVariable, _currentMaxScaleLine);
//	speedLineNiagaraComponent->SetVariableVec2(dataAsset->minScaleNameVariable, _currentMinScaleLine);
//	speedLineNiagaraComponent->SetVariableVec3(dataAsset->velocityNameVariable, -movement->Velocity);
//
//}

void APlayerCharacter::UpdateSpeedLinePostProcess()
{
	if (!_dynamicMaterial)return;

	if (movement->Velocity.Length() <= dataAsset->minSpeedDisplaySpeedLine)
	{
		//if (!speedLinePostProcessIsActivate)
		//	return;
		_dynamicMaterial->SetScalarParameterValue("Speed", 0.0f);
		_dynamicMaterial->SetScalarParameterValue("Density", 0.0f);
		speedLinePostProcessIsActivate = false;
		
	}
	else
	{
		_dynamicMaterial->SetScalarParameterValue("Speed", movement->Velocity.Length());
		_dynamicMaterial->SetScalarParameterValue("Density", movement->Velocity.Length() / movement->GetDataAsset()->maxSprintSpeed);
		speedLinePostProcessIsActivate = true;
	}

	float _timeAgilityValue = agilityComponent->GetAgilityTimeRemaning() < 0.0f ? 0.0f : agilityComponent->GetAgilityTimeRemaning() > agilityComponent->GetAgilityMaxTime() ? agilityComponent->GetAgilityMaxTime() : agilityComponent->GetAgilityTimeRemaning();
	_timeAgilityValue = _timeAgilityValue / agilityComponent->GetAgilityMaxTime();
	float _agilityValue = _timeAgilityValue < 0.0f ? 0.0f : _timeAgilityValue> 1.0f ? 1.0f : _timeAgilityValue;
	currentAgilityValue = FMath::FInterpConstantTo(currentAgilityValue, _timeAgilityValue, DELTATIME, speedAgilityValue);
	_dynamicMaterial->SetScalarParameterValue("Agillity_effect", currentAgilityValue);
	//FRAME_LOG("Agility PostProcess Value" + FString::SanitizeFloat(currentAgilityValue));

}

void APlayerCharacter::UpdateAgilityPostProcess()
{
	if (!_dynamicMaterial)return;
	if (!agilityComponent)return;
	if (!agilityComponent->GetInAgility())return;

	float _timeAgilityValue = agilityComponent->GetAgilityTimeRemaning() < 0.0f ? 0.0f : agilityComponent->GetAgilityTimeRemaning() > agilityComponent->GetAgilityMaxTime() ? agilityComponent->GetAgilityMaxTime() : agilityComponent->GetAgilityTimeRemaning();
	_timeAgilityValue = _timeAgilityValue / agilityComponent->GetAgilityMaxTime();
	float _agilityValue = _timeAgilityValue < 0.0f ? 0.0f : _timeAgilityValue> 1.0f ? 1.0f : _timeAgilityValue;
	currentAgilityValue = FMath::FInterpConstantTo(currentAgilityValue, _timeAgilityValue, DELTATIME, speedAgilityValue);
	_dynamicMaterial->SetScalarParameterValue("Agillity_effect", currentAgilityValue);
	//FRAME_LOG("Agility PostProcess Value" + FString::SanitizeFloat(currentAgilityValue));
}

void APlayerCharacter::SetStateOfBaihu(TEnumAsByte<EStateBaihu> _state)
{
	if ((hookComponent->UsingHook() && _state != HOOK))return;

	if (currentState == _state)
	{
		onNewState.Broadcast(_state);
		return;
	}
	lastState = currentState;

	currentState = _state;
	onNewState.Broadcast(_state);
}

void APlayerCharacter::SetLastStateOfBaihu(TEnumAsByte<EStateBaihu> _lastState)
{
	if (currentState == _lastState) return;

	lastState = _lastState;
}

//NEVER CALLED => USELESS METHODS
//void APlayerCharacter::SetStateOnTick(TEnumAsByte<EStateBaihu> _state)
//{
//	currentState = _state;
//	LOG("OUI OUI CEST APPELE");
//}

void APlayerCharacter::OpenPauseMenu()
{
	if (!dataAsset)return;
	if (!dataAsset->pauseMenu)return;
	EndAllAction();
	UUserWidget* _widget = CreateWidget(GetWorld(), dataAsset->pauseMenu, FName());
	_widget->AddToViewport();
	onPause.Broadcast();
}

void APlayerCharacter::Interact()
{
	if (!dataAsset)return;

	TArray<FHitResult> _results;
	FVector _loc = GetActorLocation();
	UKSL::SphereTraceMultiForObjects(this, _loc, _loc, 1000.0f, dataAsset->toInteract, false, {}, EDrawDebugTrace::ForOneFrame, _results, true); // TODO : remove draw debug sphere

	float _distance = 999999.0f;
	IInteractableInterface* _closest = nullptr;

	int _count = _results.Num();
	for (int _i = 0; _i < _count; _i++)
	{
		IInteractableInterface* _actorWithInterface = Cast<IInteractableInterface>(_results[_i].GetActor());
		if (_actorWithInterface)
		{
			const float& _actorDistance = FVector::Distance(GetActorLocation(), _results[_i].GetActor()->GetActorLocation());
			if (_actorDistance < _distance)
			{
				_distance = _actorDistance;
				_closest = _actorWithInterface;
			}
		}
	}
	if (_closest)
	{
		IInteractableInterface::Execute_Interact(_closest->_getUObject());
		return;
	}

	shieldComponent->StartShield();

}

void APlayerCharacter::IdleState()
{
	if (!cameraParams) return;
	SetStateOfBaihu(IDLE);
}

void APlayerCharacter::DisablePlayerInput()
{
	APlayerController* _controller = Cast< APlayerController>(GetController());
	if (!_controller)
	{
		LOG("NOT CONTROLLER FOUND");
	}
	DisableInput(_controller);
}

void APlayerCharacter::EnablePlayerInput()
{
	APlayerController* _controller = Cast< APlayerController>(GetController());
	if (!_controller)
	{
		LOG("NOT CONTROLLER FOUND");
	}
	EnableInput(_controller);
}


