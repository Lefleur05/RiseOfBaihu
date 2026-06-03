#include "IA/SpiritDen.h"
#include "Utility.h"
#include <NavigationSystem.h>
#include <NavMesh/RecastNavMesh.h>

ASpiritDen::ASpiritDen()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");

	mesh->SetupAttachment(RootComponent);
}

void ASpiritDen::BeginPlay()
{
	Super::BeginPlay();
	Init();
}
void ASpiritDen::Init()
{
	if (spiritRef)
	{
		spiritRef->GetOnDestroy().AddDynamic(this, &ASpiritDen::OnSpiritCapture);
		
	}
}


void ASpiritDen::RemoveCurrentEffect()
{
	currentEffect->Destroy();
}

void ASpiritDen::OnSpiritCapture()
{
	if(currentEffect)
		RemoveCurrentEffect();
	spiritIsCapture = true;
	onSpiritCapture.Broadcast();
}



void ASpiritDen::Interact_Implementation()
{
	if (spiritIsCapture)
	{
		LOG("Interact");
		onInteractChange.Broadcast();
		
		return;
	}

	if (!spiritRef|| !IsValid(spiritRef)|| !trackingEffect)
	{
		
		return;
	}
	

	if (currentEffect)
		RemoveCurrentEffect();

	UNavigationSystemV1* _navSys = UNavigationSystemV1::GetCurrent(GetWorld());
	FVector _spawnLoc = GetActorLocation() + spawnOffset;

	if (_navSys)
	{
		FNavAgentProperties _agentProps;
		_agentProps.AgentRadius = 50.0f;
		_agentProps.AgentHeight = 100.0f;

		ARecastNavMesh* _targetNavMesh = Cast<ARecastNavMesh>(_navSys->GetNavDataForProps(_agentProps, GetActorLocation()));

		if (_targetNavMesh)
		{

			FNavLocation _projectionLoc;
			if (_navSys->ProjectPointToNavigation(_spawnLoc, _projectionLoc, FVector(300), _targetNavMesh))
			{
				_spawnLoc = _projectionLoc.Location;
				LOG_CUSTOM(_spawnLoc.ToString(), Red);
			}

		}
	}


	currentEffect = GetWorld()->SpawnActor<ATrackingEffect>(trackingEffect, _spawnLoc, GetActorRotation());
	
	if (!currentEffect)
	{
		LOG_CUSTOM("pas d'effect", Red);

		return;
	}
	currentEffect->SetPlayerRef(GetWorld()->GetFirstPlayerController()->GetPawn());
	currentEffect->SetSpiritRef(spiritRef);

	// NEED TO BE IN PLAYER CHARACTER
	//TArray <TEnumAsByte< EObjectTypeQuery >> _toDetect; // => Parameter EditAnywhere
	//TArray<FHitResult> _results;
	//FVector _loc = GetActorLocation();
	//UKSL::SphereTraceMultiForObjects(this, _loc, _loc, 1000.0f, _toDetect, false, {},
	//	EDrawDebugTrace::ForOneFrame, _results, true);
	//	
	//int _count = _results.Num();
	//for (int _i = 0; _i < _count; _i++)
	//{
	//	IInteractableInterface* _actorWithInterface = Cast<IInteractableInterface>(_results[_i].GetActor());
	//	if (_actorWithInterface)
	//	{
	//		//_actorWithInterface->Execute_Interact();
	//		IInteractableInterface::Execute_Interact(_results[_i].GetActor());
	//	}
	//}
}

