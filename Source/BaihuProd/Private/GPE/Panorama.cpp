#include "GPE/Panorama.h"
#include <Kismet/GameplayStatics.h>
#include "utility.h"
#include "GameFramework/Character.h"
#include <Runtime/CinematicCamera/Public/CineCameraActor.h>
#include "Camera/CameraPlayerComponent.h"
#include "Player/PlayerCharacter.h"

/// <summary>
/// Constructor
/// </summary>
APanorama::APanorama()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	sphereCollision = CreateDefaultSubobject<USphereComponent>("SphereCollision");
	mesh->SetupAttachment(RootComponent);
	sphereCollision->SetupAttachment(RootComponent);
	sphereCollision->OnComponentBeginOverlap.AddDynamic(this, &APanorama::OnOverlapBegin);
	sphereCollision->OnComponentEndOverlap.AddDynamic(this, &APanorama::OnOverlapEnd);
	mesh->SetVisibility(false);
}

/// <summary>
/// BeginPlay
/// </summary>
void APanorama::BeginPlay()
{
	Super::BeginPlay();

	player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(WORLD, 0));
	if (!player)return;
	cam = player->GetCamera();
}

/// <summary>
/// Creates a panorama widget upon player collision if it doesn't already exists
/// </summary>
void APanorama::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (wasTriggered) return;
	ACharacter* _player = UGameplayStatics::GetPlayerCharacter(WORLD, 0);
	if (_player == Cast<ACharacter>(OtherActor))
	{
		isPlayerInRange = true;
		if (widgetToCreate && !widgetReference)
			widgetReference = CreateWidget<UPanoramaUserWidget>(WORLD, widgetToCreate);
		if (widgetReference)
		{
			widgetReference->AddToViewport();
			widgetReference->SetColor(color);
			widgetReference->SetPanoramaActor(this);
		}
	}
}

/// <summary>
/// Removes the associated panorama widget when the player leaves the collision radius if it exists
/// </summary>
void APanorama::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ACharacter* _player = UGameplayStatics::GetPlayerCharacter(WORLD, 0);
	if (_player == Cast<ACharacter>(OtherActor))
	{
		isPlayerInRange = false;
		if (widgetReference)
		{
			widgetReference->RemoveFromParent();
			widgetReference = nullptr;
		}
			
	}
}

/// <summary>
/// Tick event, progress the animation and transitions effect if the player started the animation in the panorama widget
/// </summary>
void APanorama::Tick(float DeltaTime)
{
	if (ended) return;

	if (wasTriggered && progress / cinematicTimeToComplete < 1.0f)
	{
		progress += DeltaTime;
		for (TObjectPtr<ACameraRig_Rail> _rail : cinematicRails)
			_rail->CurrentPositionOnRail = progress / cinematicTimeToComplete;
		if (autoSkip)
		{
			float _progressForFade = 1.0 / cinematicTimeToComplete * widgetReference->GetFadeTime();
			if (progress / cinematicTimeToComplete >= 1.0f - _progressForFade)
			{
				skipEnded = false;
				EndPanorama();
			}

			if (progress / cinematicTimeToComplete >= 1.0f)
			{
				onTriggered.Broadcast();
				ended = true;
				if (cam)
					cam->UseIdleAnimation(true);
			}
		}
	}
}

/// <summary>
/// This starts the panorama animation, starting some elements in the tick event too
/// </summary>
void APanorama::TriggerPanorama()
{
	if(cam)
		cam->UseIdleAnimation(false);

	wasTriggered = true;
	if (startCinematicNode)
		startCinematicNode->Trigger();
	TArray<AActor*> _actors;
	if (cinematicRails.Num() >= 1)
	{
		cinematicRails[0]->GetAttachedActors(_actors);
		for (AActor* _actor : _actors)
		{
			CAST(ACineCameraActor, _cineCamera, _actor);
			if (_cineCamera)
				WORLD->GetFirstPlayerController()->SetViewTarget(_cineCamera);
		}
	}
}

/// <summary>
/// This is called when the panorama animation needs to end, either because the transition arrived to the end, or if the player held the skip button
/// </summary>
void APanorama::EndPanorama()
{
	if (!doOnce)
	{
		doOnce = true;
		if (widgetReference)
		{
			widgetReference->TriggerCinematicEnded();
			if (endCinematicNode)
				endCinematicNode->Trigger();
			if (skipEnded)
			{
				onTriggered.Broadcast();
				ended = true;
			}
		}
	}
}

/// <summary>
/// This just resets the panorama actor to its default state, allow the replay of the panorama
/// </summary>
void APanorama::ResetPanorama()
{
	wasTriggered = false;
	progress = 0.0f;
	doOnce = false;
	ended = false;
	skipEnded = true;
	widgetReference = nullptr;
	if (widgetToCreate && !widgetReference)
		widgetReference = CreateWidget<UPanoramaUserWidget>(WORLD, widgetToCreate);
	if (widgetReference)
	{
		widgetReference->AddToViewport();
		widgetReference->SetColor(color);
		widgetReference->SetPanoramaActor(this);
	}
}

void APanorama::Interact_Implementation()
{
}
