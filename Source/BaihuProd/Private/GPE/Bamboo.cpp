#include "GPE/Bamboo.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "utility.h"
#include "Player/Component/StompComponent.h"
#include "Player/Component/DashComponent.h"
#include "Component/PlayerMovementComponent.h"

ABamboo::ABamboo()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	bambooMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	bambooMesh->SetupAttachment(RootComponent);
	bambooBounceTrigger = CreateDefaultSubobject<UBoxComponent>("Bounce");
	bambooBounceTrigger->SetupAttachment(RootComponent);
	bambooBounceTrigger->OnComponentBeginOverlap.AddDynamic(this, &ABamboo::OnBambooOverlapBegin);
}

void ABamboo::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (handle.IsValid())
		WORLD->GetTimerManager().ClearTimer(handle);
}

void ABamboo::OnBambooOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ACharacter* _character = Cast<ACharacter>(OtherActor))
		BambooLaunchPlayer(_character);
}

//void ABamboo::OnMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
//{
//	ACharacter* _playerCharacter = Cast<ACharacter>(OtherActor);
//	if (!_playerCharacter)
//	return;
//
//	LOG("AAAAAAAAAAA");
//
//	FVector _hitNormal = Hit.ImpactNormal.GetSafeNormal();
//
//	FVector _worldUp = FVector::UpVector;
//
//	float _dotWithWorldUp = FVector::DotProduct(_hitNormal, _worldUp);
//	float _dotWithInverseWorldUp = FVector::DotProduct(-_hitNormal, _worldUp);
//
//	const float _dotThreshold = 0.6f;
//	bool _isTopHit = (_dotWithWorldUp > _dotThreshold) || (_dotWithInverseWorldUp > _dotThreshold);
//
//	float _meshTopZ = bambooMesh->Bounds.Origin.Z + bambooMesh->Bounds.BoxExtent.Z;
//	float _zTolerance = 10.0f;
//	bool _nearTop = Hit.ImpactPoint.Z >= (_meshTopZ - _zTolerance);
//
//	if (_isTopHit && _nearTop)
//	{
//		LOG("BBBBBBBBBBBBBB");
//		BambooLaunchPlayer(_playerCharacter);
//	}
//}

void ABamboo::BambooLaunchPlayer(ACharacter* _character)
{
	// Get componenents & check their validity
	UDashComponent* _dash = _character->FindComponentByClass<UDashComponent>();
	UPlayerMovementComponent* _movement = _character->FindComponentByClass<UPlayerMovementComponent>();
	if (!_dash || !_movement) return;

	// Prepare player state for bounce
	_dash->ForceRefillDash();
	_movement->Velocity.Z = 0.0f;

	// Gather player velocity info 
	const FVector& _playerVelocity = _character->GetVelocity();
	const FVector& _horizontalVelocity = FVector(_playerVelocity.X, _playerVelocity.Y, 0.f);
	const float& _horizontalSpeed = _horizontalVelocity.Size();

	// Use a minimum speed so the bounce still works when moving slowly
	const float& _effectiveSpeed = FMath::Max(_horizontalSpeed, minBounceSpeed);

	// Clamp the speed to a known range (0–1 ratio)
	const float& _clampedSpeed = FMath::Clamp(_effectiveSpeed, minBounceSpeed, maxBounceSpeed);
	const float& _speedRatio = (_clampedSpeed - minBounceSpeed) / (maxBounceSpeed - minBounceSpeed);

	FVector _playerForward = _character->GetActorForwardVector().GetSafeNormal();
	if (_playerForward.IsNearlyZero())
		_playerForward = GetActorForwardVector();

	// Choose bounce behavior based on the enum 
	FVector _launchVelocity = FVector::ZeroVector;

	switch (bounceType)
	{
		//Normal bounce => like a trampoline
	case EBambooBounceType::NormalBounce:
	{
		NormalBambooBounce(_playerForward, _launchVelocity, _character);
		//break;
	}
	//  Default mode: distance increases with player speed
	case EBambooBounceType::SpeedBasedDistance:
		BambooSpeedBaseDistance(_playerForward, _launchVelocity, _character, _effectiveSpeed);
		break;
		// Fixed distance, but speed changes with input velocity
	case EBambooBounceType::FixedDistanceSpeed:
		BambooFixedDistanceSpeed(_playerForward, _launchVelocity, _character, _speedRatio);
		break;
	}

	TriggerBambooNode();
}

void ABamboo::RetriggerBambooBounce()
{
	TArray<AActor*> _overlappingActors;
	bambooBounceTrigger->GetOverlappingActors(_overlappingActors, ACharacter::StaticClass());
	if (_overlappingActors.Num() <= 0) return;
	BambooLaunchPlayer(Cast<ACharacter>(_overlappingActors[0]));
}

void ABamboo::TriggerBambooNode()
{
	if (IsValid(nodeToTrigger))
		nodeToTrigger->Trigger();
}

void ABamboo::NormalBambooBounce(FVector _playerForward, FVector _launchVelocity, ACharacter* _character)
{
	BambooDeactivateStomp(_character);

	_playerForward = _character->GetActorForwardVector();
	_launchVelocity.X = _playerForward.X * forwardBounceStrength;
	_launchVelocity.Y = _playerForward.Y * forwardBounceStrength;
	_launchVelocity.Z = verticalBounceStrength;
	// Set Velocity
	_character->GetCharacterMovement()->Velocity = _launchVelocity;
}

void ABamboo::BambooSpeedBaseDistance(FVector _playerForward, FVector _launchVelocity, ACharacter* _character, const float _effectiveSpeed)
{
	BambooDeactivateStomp(_character);

	// The faster the player moves, the farther the bounce goes
	_launchVelocity = (_playerForward * forwardBounceStrength * (_effectiveSpeed / forwardBounceStrength)) * 0.2f;
	_launchVelocity.Z = verticalBounceStrength;
	// Apply the bounce 
	_character->LaunchCharacter(_launchVelocity, false, true);
	//_character->LaunchCharacter(_launchVelocity, true, true);
}

void ABamboo::BambooFixedDistanceSpeed(FVector _playerForward, FVector _launchVelocity, ACharacter* _character, const float _speedRatio)
{
	BambooDeactivateStomp(_character);

	// Distance remains constant, but speed (duration) scales with player speed.
	// To keep distance fixed, we apply an inverse factor to the magnitude.
	const float _speedInfluence = FMath::Lerp(0.7f, 1.4f, _speedRatio); // fast = quicker bounce
	_launchVelocity = (_playerForward * forwardBounceStrength * _speedInfluence) * 0.3f;
	_launchVelocity.Z = verticalBounceStrength * _speedInfluence;
	//  Apply the bounce 
	_character->LaunchCharacter(_launchVelocity, false, true);
}

void ABamboo::BambooDeactivateStomp(ACharacter* _character)
{
	UStompComponent* _stomp = _character->FindComponentByClass<UStompComponent>();
	//If the player stomp on the bounce, stop the stomp
	if (_stomp && _stomp->GetInStomp())
		_stomp->SetInStomp(false);
}

