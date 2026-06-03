#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/SphereComponent.h>
#include <Components/SplineComponent.h>
#include "GoatMiniGameObstacle.generated.h"

class AGoatMiniGame;

UCLASS()
class AGoatMiniGameObstacle : public AActor
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<USphereComponent> collisions = nullptr;
	UPROPERTY(EditAnywhere, Category = "Basics", BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> mesh = nullptr;

private:
	UPROPERTY(EditAnywhere, Category = "Settings") float rotationSpeed = 200.0f;

	UPROPERTY(VisibleAnywhere, Category = "Debugs") float duration = 3.0f;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") float currentTime = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") TObjectPtr<AGoatMiniGame> goatMiniGameReference = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") TObjectPtr<USplineComponent> splineReference = nullptr;

public:
	FORCEINLINE void SetSpline(TObjectPtr<USplineComponent> _spline) { splineReference = _spline; }
	FORCEINLINE void SetSpawnerReference(TObjectPtr<AGoatMiniGame> _spawner) { goatMiniGameReference = _spawner; }

public:	
	AGoatMiniGameObstacle();

protected:
	virtual void Tick(float DeltaTime) override;

private:
	void MoveAlongSpline(const float& _deltatime);
	void RemoveObstacle();

	UFUNCTION() void ObstacleHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};
