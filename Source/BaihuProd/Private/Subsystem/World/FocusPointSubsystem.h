#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "FocusPointInterface.h"
#include "FocusPointSubsystem.generated.h"

UCLASS()
class UFocusPointSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	UPROPERTY() TArray<TObjectPtr<AActor>> focusPoints = {};
	UPROPERTY() float distanceMin = 5000.0f;

public:
	TArray<TObjectPtr<AActor>> GetAllFocusPoints() { return focusPoints; }

public:
	void RegisterFocusPoint(TObjectPtr<AActor> _interface);

	/// <summary>
	/// Return the closest point to focus, 
	/// making sure it is also not too far and in front of the player
	/// </summary>
	/// <param name="_playerLoc"></param>
	/// <param name="_playerForward"></param>
	/// <returns></returns>
	TObjectPtr<AActor> GetClosestFocusPoint(FVector _playerLoc, FVector _playerForward);

protected:
	virtual void Deinitialize() override;
};