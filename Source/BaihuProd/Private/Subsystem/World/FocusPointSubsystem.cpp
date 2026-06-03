#include "Subsystem/World/FocusPointSubsystem.h"
#include "Utility.h"
#include <IA/Spirit.h>

void UFocusPointSubsystem::RegisterFocusPoint(TObjectPtr<AActor> _interface)
{
	if (IFocusPointInterface* _pointToCheck = Cast<IFocusPointInterface>(_interface))
	{
		if (focusPoints.Contains(_interface)) return;
		focusPoints.Add(_interface);
	}
}

TObjectPtr<AActor> UFocusPointSubsystem::GetClosestFocusPoint(FVector _playerLoc, FVector _playerForward)
{
	int _count = focusPoints.Num();
	if (_count <= 0) return nullptr;

	TObjectPtr<AActor> _closest = nullptr;
	float _closestDistance = INFINITY;
	float _dist2D = 0.0f;
	for (int _i = 0; _i < _count; _i++) // For each point find the closest
	{
		AActor* _currentActor = focusPoints[_i];
		if (!_currentActor) continue;
		FVector _currentActorLoc = _currentActor->GetActorLocation();
		float _newDist = FVector::Distance(_playerLoc, _currentActorLoc); // Find distance between point and player
		FRotator _rot = UKML::FindLookAtRotation(_playerLoc, _currentActorLoc); // Find if point is in front of the player
		FVector _targetForward = _rot.Vector();
		double _dot = FVector::DotProduct(_playerForward, _targetForward);// => 1 = forward | -1 = backward
		_dist2D = FVector2D::Distance(FVector2D(_playerLoc.X, _playerLoc.Y), FVector2D(_currentActorLoc.X, _currentActorLoc.Y));
		// Dot check isInFront ? Dist2D check ifNotToClose without the Z axis ?
		if (_dot >= 0.5 && _dist2D >= 750.0f && _newDist < _closestDistance && _newDist < distanceMin)
		{
			_closest = _currentActor;
			_closestDistance = _newDist;
		}
	}
	if (_closest)
	{
		return _closest;
	}

	return nullptr;	
}

void UFocusPointSubsystem::Deinitialize()
{
	focusPoints.Empty();
	Super::Deinitialize();
}