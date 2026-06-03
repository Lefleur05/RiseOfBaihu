#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObstacleSpirit.generated.h"

UCLASS()
class AObstacleSpirit : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere) float lifeSpan = 15.0f;
	UPROPERTY(EditAnywhere) TArray<TObjectPtr<UStaticMesh>> allObstacleMesh = {};

public:	
	AObstacleSpirit();

protected:
	virtual void BeginPlay() override;

private:
	void SetRandomMesh();
};