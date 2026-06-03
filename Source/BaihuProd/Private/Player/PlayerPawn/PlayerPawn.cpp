// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerPawn/PlayerPawn.h"
#include <EnhancedInputSubsystems.h>
#include "EnhancedInputComponent.h"
#include "Camera/CameraPlayerComponent.h"
#include <Utility.h>
#include <Kismet/KismetSystemLibrary.h>
#include "Blueprint/UserWidget.h" 
#include "IA/InteractableInterface.h"
#include "IA/InteractableInterface.h"
#include "Player/Component/HookComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include <Kismet/GameplayStatics.h>

USpringArmComponent* APlayerPawn::GetSpringArm()
{
	return springArm;
}

// Sets default values
APlayerPawn::APlayerPawn()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	bodyCollision = CreateDefaultSubobject<UBoxComponent>("BodyCollision");
	RootComponent = bodyCollision;

	springArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	mesh = CreateDefaultSubobject<USkeletalMeshComponent>("Mesh");

	movement = CreateDefaultSubobject<UPlayerPawnMovementComponent>("Movement");
	//cameraParams = CreateDefaultSubobject<UCameraPlayerComponent>("CameraParams");
	/*hookComponent = CreateDefaultSubobject<UHookComponent>(TEXT("HookComponent"));
	*/
	dashComponent = CreateDefaultSubobject<UPawnDashComponent>(TEXT("DashComponent"));
	stompComponent = CreateDefaultSubobject<UPawnStompComponent>(TEXT("StompComponent"));

	camera->SetupAttachment(springArm);
	springArm->SetupAttachment(RootComponent);
	//bodyCollision->SetupAttachment(RootComponent);
	mesh->SetupAttachment(RootComponent);

	AddOwnedComponent(movement);
	//camera->SetupAttachment(springArm);
	/*AddOwnedComponent(hookComponent);
	AddOwnedComponent(dashComponent);
	AddOwnedComponent(stompComponent);*/
	//if (!cameraParams)return;
	//cameraParams->SetupAttachment(springArm);
	//AddOwnedComponent(cameraParams);
}

// Called when the game starts or when spawned
void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	//GetCapsuleComponent()->SetSimulatePhysics(false);

	if (!dataAsset)
	{
		LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	if (ULocalPlayer* _localPlayer = Cast<ULocalPlayer>(GetWorld()->GetFirstLocalPlayerFromController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* _inputSystem = _localPlayer->GetSubsystem< UEnhancedInputLocalPlayerSubsystem>())
		{
			_inputSystem->AddMappingContext(dataAsset->mapping, 0);
			UKismetSystemLibrary::PrintString(GetWorld(), "APlayerCharacter::BeginPlay -> AddMappingContext ");

		}
	}

}

// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (!dataAsset)
	{
		LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	/*if (!movement)
	{
		movement = Cast< UPlayerMovementComponent>(GetMovementComponent());
		if (!movement)
		{
			LOG_CUSTOM("No movement Component", Red);
		}
	}*/

	UEnhancedInputComponent* _input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Completed, this, &APlayerPawn::IdleState);
	_input->BindAction(dataAsset->pauseAction, ETriggerEvent::Started, this, &APlayerPawn::OpenPauseMenu);
	_input->BindAction(dataAsset->interactAction, ETriggerEvent::Started, this, &APlayerPawn::Interact);
	//_input->BindAction(inventoryAction, ETriggerEvent::Triggered, this, &UPlayerPawnMovementComponent::OpenInventoryMenu);

	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerPawnMovementComponent::Movement);
	_input->BindAction(dataAsset->moveAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::MovementCompleted);
	_input->BindAction(dataAsset->XlookAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerPawnMovementComponent::XRotate);
	_input->BindAction(dataAsset->YlookAction, ETriggerEvent::Triggered, movement.Get(), &UPlayerPawnMovementComponent::YRotate);
	_input->BindAction(dataAsset->jumpAction, ETriggerEvent::Started, movement.Get(), &UPlayerPawnMovementComponent::Jumping);
	_input->BindAction(dataAsset->jumpAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::StopJumping);
	_input->BindAction(dataAsset->sprintAction, ETriggerEvent::Started, movement.Get(), &UPlayerPawnMovementComponent::StartSprint);
	_input->BindAction(dataAsset->sprintAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::StopSprint);
	_input->BindAction(dataAsset->crouchSlideAction, ETriggerEvent::Started, movement.Get(), &UPlayerPawnMovementComponent::Crouching);
	_input->BindAction(dataAsset->crouchSlideAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::EndCrouching);
	_input->BindAction(dataAsset->brakeAction, ETriggerEvent::Started, movement.Get(), &UPlayerPawnMovementComponent::StartBrake);
	_input->BindAction(dataAsset->brakeAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::EndBrake);

	_input->BindAction(dataAsset->stompAction, ETriggerEvent::Started, stompComponent.Get(), &UPawnStompComponent::StartStomp);
	_input->BindAction(dataAsset->dashAction, ETriggerEvent::Triggered, dashComponent.Get(), &UPawnDashComponent::StartDash);
	/*
	_input->BindAction(dataAsset->agilityAction, ETriggerEvent::Started, movement.Get(), &UPlayerPawnMovementComponent::StartAgility);
	_input->BindAction(dataAsset->agilityAction, ETriggerEvent::Completed, movement.Get(), &UPlayerPawnMovementComponent::UseAgility);
	_input->BindAction(dataAsset->hookAction, ETriggerEvent::Triggered, hookComponent.Get(), &UHookComponent::StartHookPressed);
	_input->BindAction(dataAsset->hookAction, ETriggerEvent::Completed, hookComponent.Get(), &UHookComponent::OnHookRelease);*/

	//float _castF = Cast<float>(dataAsset->YlookAction->ValueType);
	//UKismetSystemLibrary::PrintString(GetWorld(), "AEntityPlayer::SetupPlayerInputComponent");

}

void APlayerPawn::SetStateOfBaihu(TEnumAsByte<EStateBaihuPawn> _state)
{
	/*if (!cameraParams)return;
	if (currentState == _state)
	{
		cameraParams->OnNewState().Broadcast(_state);
		//LOG("ONE FRAME ? ");
		return;
	}
	lastState = currentState;

	currentState = _state;
	cameraParams->OnNewState().Broadcast(_state);*/
	//LOG("ONE FRAME ? ");
	//cameraParams->OnNewState().Invoke();
}

void APlayerPawn::SetStateOnTick(TEnumAsByte<EStateBaihuPawn> _state)
{
	currentState = _state;
}

void APlayerPawn::OpenPauseMenu()
{
	if (!dataAsset)
	{
		LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}
	if (!dataAsset->pauseMenu)return;
	UUserWidget* _widget = CreateWidget(GetWorld(), dataAsset->pauseMenu, FName());
	_widget->AddToViewport();
}

void APlayerPawn::Interact()
{
	if (!dataAsset)
	{
		LOG_CUSTOM("Missing DataAsset", Red);
		return;
	}

	TArray<FHitResult> _results;
	FVector _loc = GetActorLocation();
	UKSL::SphereTraceMultiForObjects(this, _loc, _loc, 1000.0f, dataAsset->toInteract, false, {}, EDrawDebugTrace::ForOneFrame, _results, true); // TODO : remove draw debug sphere

	int _count = _results.Num();
	for (int _i = 0; _i < _count; _i++)
	{
		IInteractableInterface* _actorWithInterface = Cast< IInteractableInterface>(_results[_i].GetActor());
		if (_actorWithInterface)
		{
			IInteractableInterface::Execute_Interact(_results[_i].GetActor());
			return;
		}
	}

}

void APlayerPawn::IdleState()
{
	/*if (!cameraParams) return;
	SetStateOfBaihu(IDLE);*/
}

void APlayerPawn::DisablePlayerInput()
{
	APlayerController* _controller = Cast< APlayerController>(GetController());
	if (!_controller)
	{
		LOG("NOT CONTROLLER FOUND");
	}
	DisableInput(_controller);
}

void APlayerPawn::EnablePlayerInput()
{
	APlayerController* _controller = Cast< APlayerController>(GetController());
	if (!_controller)
	{
		LOG("NOT CONTROLLER FOUND");
	}
	EnableInput(_controller);
}

void APlayerPawn::LaunchCharacterCustom(FVector _launchVelocity, bool _XYOverride, bool _ZOverride)
{
	//UE_LOG(LogTemp, Verbose, TEXT("APlayerPawn::LaunchCharacterCustom '%s' (%f,%f,%f)"), *GetName(), _launchVelocity.X, _launchVelocity.Y, _launchVelocity.Z);

	FVector _finalVel = _launchVelocity;
	const FVector _velocity = movement->Velocity;

	if (!_XYOverride)
	{
		_finalVel.X += _velocity.X;
		_finalVel.Y += _velocity.Y;
	}
	if (!_ZOverride)
	{
		_finalVel.Z += _velocity.Z;
	}

	movement->Velocity = _finalVel;
	//bodyCollision->AddForce(_finalVel, FName(NAME_None), true);
	//bodyCollision->AddImpulse(_launchVelocity, FName(NAME_None),true);

	/*if (CharacterMovement)
	{
		FVector FinalVel = LaunchVelocity;
		const FVector Velocity = GetVelocity();

		if (!bXYOverride)
		{
			FinalVel.X += Velocity.X;
			FinalVel.Y += Velocity.Y;
		}
		if (!bZOverride)
		{
			FinalVel.Z += Velocity.Z;
		}

		CharacterMovement->Launch(FinalVel);

		OnLaunched(LaunchVelocity, bXYOverride, bZOverride);
	}*/
}

bool APlayerPawn::CanJump()
{
	/*//V1 With LineTrace
	TArray<TEnumAsByte< EObjectTypeQuery>> _layer;
	_layer.Add(UEngineTypes::ConvertToObjectType(ECC_Visibility));
	FHitResult _result;
	bool _hit = UKSL::LineTraceSingleForObjects(GetWorld(),
			GetActorLocation(),
			GetActorLocation() - FVector(0.0f,0.0f,bodyCollision->GetScaledBoxExtent().Z+1.0f),
			_layer,
			false,
			TArray<AActor*>(),
			EDrawDebugTrace::ForOneFrame,
			_result,
			true);*/
	if (!movement || !bodyCollision)return false;

	FVector _boxSize = bodyCollision->GetScaledBoxExtent();
	_boxSize.Z = 1.0f;
	return BoxTraceUnderPlayer(_boxSize - FVector(2.0f, 2.0f, 0.0f));

}

bool APlayerPawn::BoxTraceUnderPlayer(FVector _boxSize)
{
	if (!movement || !bodyCollision)return false;
	//V2 With BoxTrace
	FVector _worldBodyLocation = bodyCollision->GetComponentLocation();
	FVector _downActor = (-GetActorUpVector()) * bodyCollision->GetUnscaledBoxExtent().Z;
	//_worldBodyLocation = FVector(_worldBodyLocation.X, _worldBodyLocation.Y, (_worldBodyLocation.Z - bodyCollision->GetUnscaledBoxExtent().Z) - 1.0f);
	_worldBodyLocation = _worldBodyLocation + _downActor;

	TArray<TObjectPtr<AActor>> _toIgnore;
	FHitResult _result;

	bool _hit = UKismetSystemLibrary::BoxTraceSingle(
		WORLD,
		_worldBodyLocation,
		_worldBodyLocation,
		_boxSize,
		GetActorRotation(),
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		_toIgnore,
		EDrawDebugTrace::ForOneFrame,
		_result,
		true);

	return _hit;
}
