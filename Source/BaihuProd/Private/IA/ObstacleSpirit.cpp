#include "IA/ObstacleSpirit.h"

AObstacleSpirit::AObstacleSpirit()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");

	mesh->SetupAttachment(RootComponent);
}

void AObstacleSpirit::BeginPlay()
{
	Super::BeginPlay();
	
	SetRandomMesh();
	SetLifeSpan(lifeSpan);
}

void AObstacleSpirit::SetRandomMesh()
{
	UStaticMesh* _randomMesh = nullptr;
	if (allObstacleMesh.Num() <= 0) return;
	int _count = allObstacleMesh.Num();

	int _rand = FMath::RandRange(0, _count - 1);
	_randomMesh = allObstacleMesh[_rand];
	if (!IsValid(_randomMesh)) return;

	mesh->SetStaticMesh(_randomMesh);
}