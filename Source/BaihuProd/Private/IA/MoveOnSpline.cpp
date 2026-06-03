#include "IA/MoveOnSpline.h"
#include "Utility.h"
#include "../Subsystem/IASubsystem.h"
#include "Boss.h"

UMoveOnSpline::UMoveOnSpline()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UMoveOnSpline::BeginPlay()
{
	Super::BeginPlay();
	ownerRef = GetOwner();
	currentSpeed = splineWalkSpeed;
}

void UMoveOnSpline::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!canMove)return;
	UpdateSplineSpeed(DeltaTime);
	MoveOnSpline(DeltaTime);
	
	//FRAME_LOG("Current Spirit Speed : " + FString::SanitizeFloat(currentSpeed));
	//FRAME_LOG("Current Time In SlowDown : " + FString::SanitizeFloat(currentSlowTime));
}

void UMoveOnSpline::MoveOnSpline(float _deltaTime)
{
	if (!spline) return;
	USplineComponent* _spline = spline->GetSpline();
	if (!_spline) return;

	float _speed = _deltaTime * currentSpeed;
	if(canReverse)
		distanceAlongSpline += _speed * (needToReverse ? -1.0f : 1.0f);
	else
	{
		distanceAlongSpline += _speed;
	}

	FTransform _newTransform = FTransform();
	_newTransform = _spline->GetTransformAtDistanceAlongSpline(distanceAlongSpline, ESplineCoordinateSpace::World);
	
	ownerRef->SetActorRelativeLocation(_newTransform.GetLocation());
	ownerRef->SetActorRelativeRotation(_newTransform.GetRotation());
	if(needToReverse)
		ownerRef->AddActorLocalRotation(FRotator(0.0, 180.0, 0.0));
	bool _isLoopDone = needToReverse ? distanceAlongSpline <= 0.0f : distanceAlongSpline >= _spline->GetSplineLength();
	if (_isLoopDone &&canLoop)
		needToReverse ? distanceAlongSpline = _spline->GetSplineLength() : distanceAlongSpline = 0.0f;
}

void UMoveOnSpline::LaunchDecreaseSpeed()
{
	onChangeState.Broadcast(ESpiritState::SS_SLOWDOWN);
	TIMER_LOOP(this, timerSlowDown, DecreaseSpeed(), 0.01f, 0.01f);
}

void UMoveOnSpline::DecreaseSpeed()
{
	currentSlowTime += DELTATIME;
	float _interpSpeed =  (splineRunSpeed - splineWalkSpeed) / timeToSlowDown;
	float _newSpeed = FMath::FInterpTo(currentSpeed, splineWalkSpeed, DELTATIME, _interpSpeed);
	currentSpeed = FMath::Min(currentSpeed, _newSpeed);
	if (currentSpeed <= splineWalkSpeed)
	{
		GetWorld()->GetTimerManager().ClearTimer(timerSlowDown);
		currentSpeed = splineWalkSpeed;
		currentSlowTime = 0.0f;
		onChangeState.Broadcast(ESpiritState::SS_WALK);
		currentState = ESpiritState::SS_WALK;
		onReturnedWalk.Broadcast();
		
		SUBSYSTEM(UIASubsystem)->OnAIStopChased().Broadcast(Cast<ABoss>(GetOwner()) != nullptr);

		
	}
}

void UMoveOnSpline::UpdateSplineSpeed(float DeltaTime)
{
	
	if (isTurning)return;

	
	if (currentState == ESpiritState::SS_WALK&&parameters)
	{

		const float _interpDuration = 0.25;
		float _alpha = FMath::Clamp(DeltaTime / _interpDuration, 0.0f, 1.0f);

		//float _currentSpeed =FMath::FInterpTo<float>( currentSpeed,splineWalkSpeed, DeltaTime,1);
		float _currentSpeed = FMath::Lerp<float>(currentSpeed, splineWalkSpeed,_alpha);
		for (FParkourParameters _parameter : parameters->parameters)
		{
			if (_parameter.start<distanceAlongSpline && _parameter.end>distanceAlongSpline)
				//_currentSpeed = FMath::FInterpTo<float>(currentSpeed, _parameter.speed, DeltaTime, 1);
				_currentSpeed = FMath::Lerp<float>(currentSpeed, _parameter.speed, _alpha);
		}
		currentSpeed = _currentSpeed;
	}
	else if (currentState == ESpiritState::SS_RUN)
	{
		currentSpeed = FMath::FInterpTo(currentSpeed, splineRunSpeed, DeltaTime, acceleration);
	}
}

void UMoveOnSpline::EndPlay(const EEndPlayReason::Type _end)
{
	Super::EndPlay(_end);
	CLEAR_TIMER(timerResetFlee);
	CLEAR_TIMER(timerSlowDown);
}

void UMoveOnSpline::StartFlee(bool _needReverse)
{
	currentState = ESpiritState::SS_RUN;

	if (timerResetFlee.IsValid())			
		GetWorld()->GetTimerManager().ClearTimer(timerResetFlee);

	if (timerSlowDown.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(timerSlowDown);

	if (!alreadyTurned && _needReverse && !isTurning)
	{
		alreadyTurned = true;
		isTurning = true;
		currentSpeed *= turnSpeedMultiplier;
		FTimerHandle _turnTimer;
		GetWorld()->GetTimerManager().SetTimer(_turnTimer, this, &UMoveOnSpline::Turn, turnAroundDuration,false);
		
	}
	

	isFleeing = true;
	onChangeState.Broadcast(ESpiritState::SS_RUN);

	SUBSYSTEM(UIASubsystem)->OnAIChased().Broadcast(Cast<ABoss>(GetOwner()) != nullptr);
}

void UMoveOnSpline::StopFlee()
{
	currentState = ESpiritState::SS_SLOWDOWN;
	isFleeing = false;
	currentSlowTime = 0.0f;
	TIMER(this, timerResetFlee, LaunchDecreaseSpeed(), timeToStartSlowDown);
}

void UMoveOnSpline::GenerateSpline()
{
	if (!toSpawn)return;
	if (spline)
		GetWorld()->DestroyActor(spline);
	
	spline = GetWorld()->SpawnActor<ASplineSpirit>(toSpawn, GetOwner()->GetTransform());
}

void UMoveOnSpline::DrawParkour()
{
	USplineComponent* _spline = spline->GetSpline();
	float _splineLenght = _spline->GetSplineLength();
	UWorld* _world = GetWorld();

	float _stepSize = _splineLenght > 100.0f ? 100.0f : 1.0f;

	DrawDebugBox(_world, _spline->GetLocationAtDistanceAlongSpline(0, ESplineCoordinateSpace::World), FVector(20, 20, 20), FColor::Black, false, 20);


	int _step = _splineLenght / _stepSize;
	FColor _debugColor = FColor::Yellow;
	float _distance = 0;

	for (int i = 0; i < _step; i++)
	{
		_debugColor = FColor::Yellow;
		_distance = _step * i;



		for (FParkourParameters _parameter : parameters->parameters)
		{
			if (_distance > _parameter.start && _distance < _parameter.end)
			{
				_debugColor = _parameter.color;
			}
		}

		DrawDebugSphere(_world, _spline->GetLocationAtDistanceAlongSpline(_distance, ESplineCoordinateSpace::World), 20, 12, _debugColor,false,20);
	}
}

void UMoveOnSpline::Turn()
{
	needToReverse = !needToReverse;
	isTurning = false;
}
