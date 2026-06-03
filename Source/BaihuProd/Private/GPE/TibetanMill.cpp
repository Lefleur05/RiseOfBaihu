// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/TibetanMill.h"
#include<Utility.h>
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include <Kismet/GameplayStatics.h>



// Sets default values
ATibetanMill::ATibetanMill()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	body = CreateDefaultSubobject<USkeletalMeshComponent>("Body");

	body->SetupAttachment(RootComponent);
}

void ATibetanMill::EndPlay(const EEndPlayReason::Type _end)
{
	Super::EndPlay(_end);

	CLEAR_TIMER(detectPlayerTimer);
}

// Called when the game starts or when spawned
void ATibetanMill::BeginPlay()
{
	Super::BeginPlay();
	TIMER_LOOP(this, detectPlayerTimer, DetectPlayer(), 0.0f, 0.3f);

	
}
void ATibetanMill::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (!body)return;
	matOrigin=body->GetMaterial(0);
}
// Called every frame
void ATibetanMill::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (isActivate)
	{
		DodgePLayer(DeltaTime);
		Vortex(DeltaTime);
		CheckTimer(DeltaTime);
	}

}

void ATibetanMill::DetectPlayer()
{
	if (!canBeActivate || isActivate)return;
	TArray<AActor*>_actors;
	FVector _location = GetActorLocation();
	FHitResult _hit;
	if (UKismetSystemLibrary::SphereTraceSingleForObjects(this, _location, _location, distance, layout, false, _actors, EDrawDebugTrace::ForOneFrame, _hit, true))
	{
		CAST(ACharacter, _player, _hit.GetActor());
		if (_player)
		{
			FVector _velocity = _player->GetCharacterMovement()->Velocity;
			float _speed = _velocity.Length();
			if (_speed < speedDetect)return;
			if(sound)
				UGameplayStatics::PlaySoundAtLocation(this, sound, _location);
			isActivate = true;
			onActivate.Broadcast(this);

		}
	}
}

void ATibetanMill::CheckTimer(float DeltaTime)
{
	currentTimer += DeltaTime;
	if (currentTimer > validTime)
	{
		isActivate = false;
		currentTimer = 0.0f;
		if (UAnimInstance* _anim = body->GetAnimInstance())
		{
			FProperty* _prop = _anim->GetClass()->FindPropertyByName("BoneYaw");

			if (FFloatProperty* _floatProp = CastField<FFloatProperty>(_prop))
			{
				_floatProp->SetPropertyValue_InContainer(_anim, 0.0f);
			}

			FProperty* _prop1 = _anim->GetClass()->FindPropertyByName("Accumulation");

			if (FFloatProperty* _floatProp1 = CastField<FFloatProperty>(_prop1))
			{
				_floatProp1->SetPropertyValue_InContainer(_anim, 0.0f);
			}
			LOG_CUSTOM("Stop", Red);
		}
	}
}

void ATibetanMill::Vortex(float DeltaTime)
{
	//easeInOutQuint
	//return x < 0.5 ? 16 * x * x * x * x * x : 1 - Math.pow(-2 * x + 2, 5) / 2;

	float _percent = currentTimer / validTime;
	float _value = _percent < 0.5f ? 16 * _percent * _percent * _percent * _percent * _percent : 1 - FMath::Pow(-2 * _percent + 2,5) / 2;
	float _progression = 1- _value;
	//float _progression =  _value-1;
	float _speed = rotateSpeed * _progression*DeltaTime;

	/*if (!body)return;

	int32 _boneIndex = body->GetBoneIndex(FName(boneToRotate));
	if (_boneIndex != INDEX_NONE)
	{
		FTransform _boneTransform = body->BoneSpaceTransforms[_boneIndex];

		FRotator _newRot = _boneTransform.GetRotation().Rotator();
		_newRot.Yaw += _speed;

		_boneTransform.SetRotation(FQuat(_newRot));
		body->BoneSpaceTransforms[_boneIndex] = _boneTransform;
		body->RefreshBoneTransforms();
	}*/
	if (UAnimInstance* _anim = body->GetAnimInstance())
	{
		FProperty* _prop = _anim->GetClass()->FindPropertyByName("BoneYaw");

		if (FFloatProperty* _floatProp = CastField<FFloatProperty>(_prop))
		{
			_floatProp->SetPropertyValue_InContainer(_anim, _speed);
		}
	}
	
	/*AddActorWorldRotation(FRotator(0, _speed, 0));*/
}

void ATibetanMill::DodgePLayer(float DeltaTime)
{
	FVector _loc = GetActorLocation();
	TArray<AActor*>_actors;
	FHitResult _hit;
	if(!UKismetSystemLibrary::SphereTraceSingleForObjects(this, _loc, _loc, byPassDistance, layout, false, _actors, EDrawDebugTrace::ForOneFrame, _hit, true))return;
	CAST(ACharacter, _player, _hit.GetActor());
	FVector _playerLoc = _player->GetActorLocation();
	FVector _velocity = _player->GetCharacterMovement()->Velocity;
	float _speed = _velocity.Length();
	if (_speed < 1400)return;
	FVector _dir = _loc - _playerLoc;
	float _distance = _dir.Length() + byPassDistance;
	_dir.Normalize();
	float _forwardCross = FVector::DotProduct(_player->GetActorForwardVector(), _dir);
	if (_forwardCross < 0.2f)return;
	float _Rightcross = FVector::DotProduct(_player->GetActorRightVector(), _dir);
	bool _select = _Rightcross > 0;
	float _valueSelect=UKismetMathLibrary::SelectFloat(-80, 80, _select);
	FVector _finalDir =_dir.RotateAngleAxis( _valueSelect, FVector(0, 0, 1));
	_finalDir *= _distance;
	FVector _targetPos = _finalDir + _playerLoc;
	FVector _newPos = FMath::VInterpTo(_playerLoc, _targetPos,DeltaTime,1.5);
	FVector _newLoc = FVector(_newPos.X, _newPos.Y, _playerLoc.Z);
	_player->SetActorLocation(_newLoc);

}

