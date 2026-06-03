#include "IA/SpiritDetectionComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Spirit.h"
#include <IA/MoveOnSpline.h>
#include "Boss.h"

USpiritDetectionComponent::USpiritDetectionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void USpiritDetectionComponent::BeginPlay()
{
	Super::BeginPlay();
	InitParameter();
}

void USpiritDetectionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!canDetect) return;
	TryDetect(DeltaTime);
}

void USpiritDetectionComponent::InitParameter()
{
	owner = Cast<ASpirit>(GetOwner());
	if (!owner) return;
	detectionRadius = owner->GetDetectionRadius();
}

void USpiritDetectionComponent::TryDetect(float DeltaTime)
{
	FVector _pos = owner->GetActorLocation();
	FHitResult _result;
	bool _hit = UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(), 
		_pos, //Start
		_pos, //End
		detectionRadius, // Radius
		toDetect, // Actor To Detect
		false, // Trace Complex
		{}, // Actors To Ignore
		EDrawDebugTrace::ForOneFrame, // TypeDuration
		_result, // Out Result
		true, // Ignore self
		FLinearColor::Blue,// Basic Color
		FLinearColor::Red, // Hit Color
		0.0f); // duration

	///
	/// Check if there is a change in behaviour :
	/// => Hit but not Flee : Start to flee
	/// => Not Hit but Flee : Stop fleeing
	/// => Both equal (true or false doesn't matter) : Need to stay in current State
	///
	//if (_hit != owner->GetIsFleeing())  // XOR Boolean Operand
	//{
		if (_hit)
		{
			/*FVector _hitLocation = _result.GetActor()->GetActorLocation();
			FVector _ownerLoc = owner->GetActorLocation();
			FVector _ownerForward = owner->GetActorForwardVector();

			_ownerForward.Normalize();

			FVector _posToCompare = _ownerLoc - _hitLocation;
			_posToCompare.Normalize();
			
			float _dot = FVector::DotProduct(_ownerForward, _posToCompare);

			bool _needReverse = _dot < 0.0f;
			onStartFlee.Broadcast(_needReverse);*/
			UMoveOnSpline* _splineOwner = owner->GetMoveOnSplineComponent();
			if (!_splineOwner) return;
			ASplineSpirit* _splineSpirit = _splineOwner->GetSpline();
			if (!_splineSpirit)return;
			USplineComponent* _spline = _splineSpirit->GetSpline();
			if (!_spline) return;


			bool _needToReverse = _splineOwner->GetNeedToReverse();

			/*float _speed = DeltaTime * _splineOwner->GetCurrentSpeed();
			float _distanceAlongSplineF = 0;
			float _distanceAlongSplineB = 0;
			FVector _fLoc = FVector::Zero();
			FVector _bLoc = FVector::Zero();
			float _factordist =_spline->GetSplineLength()*5/100;
			float _dist = 0;*/

			
			/* _distanceAlongSplineF = _splineOwner->GetDistanceAlongSpline()+ (_needToReverse ? -1.0f : 1.0f)* _factordist;
			 _distanceAlongSplineB = _splineOwner->GetDistanceAlongSpline()+ (!_needToReverse ? -1.0f : 1.0f)* _factordist;

			 _fLoc = _spline->GetLocationAtDistanceAlongSpline(_distanceAlongSplineF, ESplineCoordinateSpace::World);
			 _bLoc = _spline->GetLocationAtDistanceAlongSpline(_distanceAlongSplineB, ESplineCoordinateSpace::World);
			 _factordist += 20;
			 _dist = FVector::Distance(_fLoc, _bLoc) ;*/
			/* if (_dist < _spline->GetSplineLength() * 7.5f / 100)
			 {
				 _factordist += _spline->GetSplineLength() * 20 / 100;
				 _distanceAlongSplineF = _splineOwner->GetDistanceAlongSpline() + (_needToReverse ? -1.0f : 1.0f) * _factordist;
				 _distanceAlongSplineB = _splineOwner->GetDistanceAlongSpline() + (!_needToReverse ? -1.0f : 1.0f) * _factordist;

				 _fLoc = _spline->GetLocationAtDistanceAlongSpline(_distanceAlongSplineF, ESplineCoordinateSpace::World);
				 _bLoc = _spline->GetLocationAtDistanceAlongSpline(_distanceAlongSplineB, ESplineCoordinateSpace::World);
				
			 }*/
			
			 float _playerKey = _spline->FindInputKeyClosestToWorldLocation(_result.GetActor()->GetActorLocation());
			 float _playerDist = _spline->GetDistanceAlongSplineAtSplineInputKey(_playerKey);
			 FVector _pLoc= _spline->GetLocationAtDistanceAlongSpline(_playerDist, ESplineCoordinateSpace::World);

			


			/*DrawDebugSphere(GetWorld(), _fLoc, 20, 10,FColor::Green);
			DrawDebugSphere(GetWorld(), _bLoc, 20, 10,FColor::Red);*/
			DrawDebugSphere(GetWorld(), _pLoc, 20, 10,FColor::Blue);
			DrawDebugSphere(GetWorld(), _result.GetActor()->GetActorLocation(), 100, 10,FColor::Yellow);

 			/*float _distanceF = FVector::Distance(_fLoc, _result.GetActor()->GetActorLocation());
			float _distanceB = FVector::Distance(_bLoc, _result.GetActor()->GetActorLocation());*/

			//_needToReverse = _distanceB>_distanceF && FMath::Abs(_distanceB- _distanceF)>40.f ;
			
			float _distanceSpline = _splineOwner->GetDistanceAlongSpline();
			/*LOG_CUSTOM(FString::SanitizeFloat(_distanceSpline), Red);
			LOG_CUSTOM(FString::SanitizeFloat(_playerDist), Green);*/
			float _delta  = (_playerDist - _distanceSpline);
			float _splineLength = _spline->GetSplineLength();

			if (_delta > _splineLength * 0.5f)
				_delta -= _splineLength;
			if (_delta < -_splineLength * 0.5f)
				_delta += _splineLength;

			//LOG_CUSTOM(FString::SanitizeFloat(_delta), Green);
			bool _playerisAhead = _delta > 0.0f;
			_needToReverse = (_needToReverse == false && _playerisAhead) || (_needToReverse == true && !_playerisAhead);
			/*if((_needToReverse&&currentTimeDirChange>=minDirChangeDelay) || !owner->GetIsFleeing())
			{
			 onStartFlee.Broadcast(_needToReverse);
			 currentTimeDirChange = 0;
			}*/
			 if ((_needToReverse && currentTimeDirChange >= minDirChangeDelay) || !owner->GetIsFleeing())
			 {
				 if (owner)
				 {
						 //LOG_CUSTOM("Cours !", Red);
					 ABoss* _boss = Cast<ABoss>(owner);
					 if (_boss)
					 {
						 _boss->TakeABreak(false);
					 }
				 }
				 onStartFlee.Broadcast(_needToReverse);
				 currentTimeDirChange = 0;
			 }

		}
		else
		{
			if (owner->GetIsFleeing())
			{
				onStopFlee.Broadcast();

			}
		}
		currentTimeDirChange += DeltaTime;

	/*}*/
}
