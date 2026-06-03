#include "IA/SplineSpirit.h"
#include "Utility.h"

ASplineSpirit::ASplineSpirit()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

	splinePath = CreateDefaultSubobject<USplineComponent>("SplinePath");
	splinePath->SetupAttachment(RootComponent);
}

void ASplineSpirit::BeginPlay()
{
	Super::BeginPlay();
	
	if (useDebug)
		DebugPath();
}

void ASplineSpirit::DebugPath()
{
	if (!splinePath) return;

	int _count = splinePath->GetNumberOfSplinePoints();
	FVector _previousLoc = FVector(0);
	for (int _i = 0; _i < _count; _i++)
	{
		FVector _currentLoc = splinePath->GetLocationAtSplinePoint(_i, WORLD_SPACE);
		UKSL::DrawDebugSphere(this,
			_currentLoc,
			50.0f,
			4,
			FLinearColor::Yellow,
			300.0f,
			1.0f);

		if (_previousLoc != FVector(0))
		{
			float _distanceStart = splinePath->GetDistanceAlongSplineAtLocation(_previousLoc, WORLD_SPACE);
			float _distanceEnd = splinePath->GetDistanceAlongSplineAtLocation(_currentLoc, WORLD_SPACE);
			
			float _step = (_distanceEnd - _distanceStart) / debugNumber;
			
			for (int _j = 1; _j < debugNumber; _j++)
			{
				float _distance = _distanceStart + _step * _j;

				FVector _locInSpline = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
				UKSL::DrawDebugSphere(this,
					_locInSpline,
					50.0f,
					4,
					FLinearColor::Blue,
					300.0f,
					1.0f);
			}
		}
		_previousLoc = _currentLoc;
	}
	float _distanceStart = splinePath->GetDistanceAlongSplineAtLocation(_previousLoc, WORLD_SPACE);
	float _distanceEnd = splinePath->GetSplineLength();

	float _step = (_distanceEnd - _distanceStart) / debugNumber;

	for (int _j = 1; _j < debugNumber; _j++)
	{
		float _distance = _distanceStart + _step * _j;

		FVector _locInSpline = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
		UKSL::DrawDebugSphere(this,
			_locInSpline,
			50.0f,
			4,
			FLinearColor::Blue,
			300.0f,
			1.0f);
	}
}

void ASplineSpirit::AdaptToLandscape()
{
	TArray<FVector> _newPoints = {};
	TArray<FVector> _tangents = {}; // Stock the tangent of every point to reattribute them to the new points

	int _count = splinePath->GetNumberOfSplinePoints();
	for (int _i = 0; _i < _count; _i++)
	{
		FVector _actualPoint = splinePath->GetLocationAtSplinePoint(_i, WORLD_SPACE);
		FVector _tangent = splinePath->GetTangentAtSplinePoint(_i, WORLD_SPACE);

		FVector _newPoint = GetLocationByImpactPoint(_actualPoint);
		
		_newPoints.Add(_newPoint);
		_tangents.Add(_tangent);
	}

	splinePath->SetSplineWorldPoints(_newPoints);
	for (int _i = 0; _i < _count; _i++)
	{
		splinePath->SetTangentAtSplinePoint(_i, _tangents[_i], WORLD_SPACE);
	}
}

FVector ASplineSpirit::GetLocationByImpactPoint(FVector _location)
{
	FVector _start = _location + FVector(0, 0, 200);
	FVector _end = _location + FVector(0, 0, -10000);
	FHitResult _result = FHitResult();

	bool _hit = UKSL::LineTraceSingleForObjects(GetWorld(), _start, _end, layersToDetect, false, {}, EDrawDebugTrace::ForDuration, _result, true, FLinearColor::Red, FLinearColor::Green, 5.0f);
	if (_hit)
	{
		FVector _impactPoint = _result.ImpactPoint;
		_impactPoint += FVector(0, 0, zOffsetForPlacement);
		return _impactPoint;
	}
	
	return _location;
}

//void ASplineSpirit::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
//{
//	Super::PostEditChangeProperty(PropertyChangedEvent);
//
//	if (PropertyChangedEvent.Property && PropertyChangedEvent.Property->GetFName() == GET_MEMBER_NAME_CHECKED(ASplineSpirit, pointToShow))
//	{
//		ClampPointToShow();
//		FVector _point = splinePath->GetSplinePointAt(pointToShow, WORLD_SPACE).Position;
//		FlushPersistentDebugLines(GetWorld());
//		UKSL::DrawDebugSphere(GetWorld(), _point, 50.0f, 6, FColor::Magenta, 100.0f);
//	}
//}

//void ASplineSpirit::PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent)
//{
//	Super::PostEditChangeChainProperty(PropertyChangedEvent);
//
//	if (PropertyChangedEvent.Property && PropertyChangedEvent.Property->GetFName() == GET_MEMBER_NAME_CHECKED(ASplineSpirit, pointToShow))
//	{
//		ClampPointToShow();
//		FVector _point = splinePath->GetSplinePointAt(pointToShow, WORLD_SPACE).Position;
//		FlushPersistentDebugLines(GetWorld());
//		UKSL::DrawDebugSphere(GetWorld(), _point, 50.0f, 6, FColor::Magenta, 100.0f);
//	}
//}

void ASplineSpirit::ClampPointToShow()
{
	int _max = splinePath->GetNumberOfSplinePoints();
	if (pointToShow > _max)
	{
		pointToShow = 1;
	}
	else if (pointToShow < 1)
	{
		pointToShow = _max;
	}
}

void ASplineSpirit::RefineSplineAtPoint()
{
	FSplinePoint _point = splinePath->GetSplinePointAt(pointToShow, WORLD_SPACE);
	FSplinePoint _nextPoint = splinePath->GetSplinePointAt(pointToShow + 1, WORLD_SPACE);
	FSplinePoint _previousPoint = splinePath->GetSplinePointAt(pointToShow - 1, WORLD_SPACE);

	FHitResult _resultNext;
	FHitResult _resultPrevious;

	bool _hitNext = UKSL::LineTraceSingleForObjects(GetWorld(), _point.Position, _nextPoint.Position, layersToDetect, false, {}, EDrawDebugTrace::ForDuration, _resultNext, true);
	bool _hitPrevious = UKSL::LineTraceSingleForObjects(GetWorld(), _point.Position, _previousPoint.Position, layersToDetect, false, {}, EDrawDebugTrace::ForDuration, _resultPrevious, true);

	if (_hitNext)
	{
		float _cDist = splinePath->GetDistanceAlongSplineAtSplinePoint(pointToShow); // Get the distance at current point
		float _nDist = splinePath->GetDistanceAlongSplineAtSplinePoint(pointToShow + 1); // Get the distance at next point
		float _distance = _cDist + ((_nDist - _cDist) / 2.0f); // Get the distance along the spline between the next and current point		

		FVector _newPoint = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
		_newPoint.Z += zOffsetForPlacement;
		FVector _correctedLocation = GetLocationByImpactPoint(_newPoint);
		splinePath->AddSplinePointAtIndex(_correctedLocation, pointToShow + 1, WORLD_SPACE);
	}
	if (_hitPrevious)
	{
		float _cDist = splinePath->GetDistanceAlongSplineAtSplinePoint(pointToShow); // Get the distance at current point
		float _pDist = splinePath->GetDistanceAlongSplineAtSplinePoint(pointToShow - 1); // Get the distance at previous point
		float _distance = _pDist + ((_cDist - _pDist) / 2.0f); // Get the distance along the spline between the previous and current point		

		FVector _newPoint =	splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
		_newPoint.Z += zOffsetForPlacement;
		FVector _correctedLocation = GetLocationByImpactPoint(_newPoint);
		splinePath->AddSplinePointAtIndex(_correctedLocation, pointToShow, WORLD_SPACE);

		pointToShow++; // with an addition of a point the point to show is now at another index
	}
}

void ASplineSpirit::RefineAllSpline()
{
	TArray<FVector> _newSpline = {};
	int _count = splinePath->GetNumberOfSplinePoints();
	for (int _i = 1; _i < _count; _i++)
	{
		FVector _point = splinePath->GetSplinePointAt(_i, WORLD_SPACE).Position;
		_newSpline.Add(_point);
		FVector _nextPoint = splinePath->GetSplinePointAt(_i + 1, WORLD_SPACE).Position;
		FHitResult _result;

		bool _hit = UKSL::LineTraceSingleForObjects(GetWorld(), _point, _nextPoint, layersToDetect, false, {}, EDrawDebugTrace::ForDuration, _result, true);
		if (_hit)
		{
			float _cDist = splinePath->GetDistanceAlongSplineAtSplinePoint(_i);
			float _nDist = splinePath->GetDistanceAlongSplineAtSplinePoint(_i + 1);
			float _distance = _cDist + ((_nDist - _cDist) / 2.0f);

			FVector _newPoint = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
			_newPoint.Z += zOffsetForPlacement;
			FVector _correctedLocation = GetLocationByImpactPoint(_newPoint);
			_newSpline.Add(_correctedLocation);
		}
	}
	FVector _lastPoint = splinePath->GetSplinePointAt(_count, WORLD_SPACE).Position;
	_newSpline.Add(_lastPoint);
	FVector _nextPoint = splinePath->GetSplinePointAt(1, WORLD_SPACE).Position;
	FHitResult _result;
	bool _hit = UKSL::LineTraceSingleForObjects(GetWorld(), _lastPoint, _nextPoint, layersToDetect, false, {}, EDrawDebugTrace::ForDuration, _result, true);
	if (_hit)
	{
		float _cDist = splinePath->GetDistanceAlongSplineAtSplinePoint(_count);
		float _nDist = splinePath->GetSplineLength();
		float _distance = _cDist + ((_nDist - _cDist) / 2.0f);

		FVector _newPoint = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
		_newPoint.Z += zOffsetForPlacement;
		FVector _correctedLocation = GetLocationByImpactPoint(_newPoint);
		_newSpline.Add(_correctedLocation);
	}

	splinePath->SetSplinePoints(_newSpline, WORLD_SPACE);
}

void ASplineSpirit::RefineAllSplineOtherMethod()
{
	TArray<FVector> _newSpline = {};
	float _length = splinePath->GetSplineLength();
	int _count = _length / stepToAdapt;
	for (int _i = 0; _i < _count; _i++)
	{
		float _distance = stepToAdapt * _i;
		//UE_LOG(LogTemp, Log, TEXT("%f"), _distance);
		FVector _point = splinePath->GetLocationAtDistanceAlongSpline(_distance, WORLD_SPACE);
		FVector _correctedPoint = GetLocationByImpactPoint(_point);
		_newSpline.Add(_correctedPoint);
	}
	splinePath->SetSplinePoints(_newSpline, WORLD_SPACE);
	//WIP_AdaptToLandscape();
}
