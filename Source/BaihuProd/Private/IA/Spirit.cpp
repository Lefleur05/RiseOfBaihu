#include "Spirit.h"
#include <Kismet/GameplayStatics.h>
#include <Player/PlayerCharacter.h>
#include "SpiritDetectionComponent.h"
#include <Kismet/KismetMathLibrary.h>
#include "../Subsystem/World/FocusPointSubsystem.h"
#include "MaskAttack.h"
#include "Boss.h"
#include "../Subsystem/IASubsystem.h"


ASpirit::ASpirit()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	mesh = CreateDefaultSubobject<USkeletalMeshComponent>("Mesh");
	//textRender = CreateDefaultSubobject<UTextRenderComponent>("DebugText");
	moveOnSplineComponent = CreateDefaultSubobject<UMoveOnSpline>("MoveOnSplineComponent");
	detectionComponent = CreateDefaultSubobject<USpiritDetectionComponent>("DetectionComponent");
	maskAttack = CreateDefaultSubobject<UMaskAttack>("MaskAttack");
	hitSphere = CreateDefaultSubobject<USphereComponent>("HitSphere");

	mesh->SetupAttachment(RootComponent);
	hitSphere->SetupAttachment(RootComponent);
	//textRender->SetupAttachment(RootComponent);
	AddOwnedComponent(moveOnSplineComponent);
	AddOwnedComponent(detectionComponent);
	AddOwnedComponent(maskAttack);
}

void ASpirit::BeginPlay()
{
	Super::BeginPlay();
	InitMovement();

	if (!mesh) return;
	mesh->OnComponentBeginOverlap.RemoveDynamic(this, &ASpirit::OnOverlapBegin);
	mesh->OnComponentBeginOverlap.AddDynamic(this, &ASpirit::OnOverlapBegin);

	if (detectionComponent)
	{
		detectionComponent->GetOnStartFlee().RemoveDynamic(moveOnSplineComponent.Get(), &UMoveOnSpline::StartFlee);
		detectionComponent->GetOnStartFlee().AddDynamic(moveOnSplineComponent.Get(), &UMoveOnSpline::StartFlee);
		detectionComponent->GetOnStopFlee().RemoveDynamic(moveOnSplineComponent.Get(), &UMoveOnSpline::StopFlee);
		detectionComponent->GetOnStopFlee().AddDynamic(moveOnSplineComponent.Get(), &UMoveOnSpline::StopFlee);
	}

	/*if (moveOnSplineComponent)
	{
		moveOnSplineComponent->GetOnChangeState().RemoveDynamic(this, &ASpirit::UpdateText);
		moveOnSplineComponent->GetOnChangeState().AddDynamic(this, &ASpirit::UpdateText);
	}	*/

	if (hitSphere)
	{
		hitSphere->OnComponentBeginOverlap.AddDynamic(this, &ASpirit::CustomOnContact);
	}

	cameraTransform = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent();

	//UpdateText(ESpiritState::SS_WALK);

	Execute_RegisterFocusPoint(this);
}

void ASpirit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Debug();
}

void ASpirit::InitMovement()
{
	if (moveOnSplineComponent)
	{
		//moveOnSplineComponent->SetSpline(spline);
		moveOnSplineComponent->SetSplineWalkSpeed(walkSpeed);
		moveOnSplineComponent->SetSplineRunSpeed(runSpeed);
		moveOnSplineComponent->SetTimeToSlowDown(timeForDecreasingSpeed);
		moveOnSplineComponent->SetTimeToStartSlowDown(timeToStartSlowDown);
	}
}

void ASpirit::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* _otherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{	
	//LOG_CUSTOM(OverlappedComp->GetName(), Yellow);
	//LOG_CUSTOM(OtherComp->GetName(), Yellow);
	//CAST(APlayerCharacter, _player, _otherActor);

	/*if (_player)
		OnContact();*/
}

void ASpirit::OnContact()
{
	// ACHIEVEMENT
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	if(deathSound)
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), deathSound, GetActorLocation(), 0.5f);
	
	onDeath.Broadcast();
	SUBSYSTEM(UIASubsystem)->OnAIStopChased().Broadcast(Cast<ABoss>(this) != nullptr);

	StopAllComponents();
	FTimerHandle _timer;
	GetWorld()->GetTimerManager().SetTimer(_timer, this, &ASpirit::Die, 5, false);

	//Destroy();
}

void ASpirit::CustomOnContact(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	CAST(APlayerCharacter, _player, OtherActor);

	if (_player && !isDead)
	{
		isDead = true;
		OnContact();
	}
	//OnContact();
}

void ASpirit::Debug()
{
	if (!useDebug) return;
	//DisplayTextFacingCamera();
}

//void ASpirit::DisplayTextFacingCamera()
//{
//	if (!textRender) return;
//
//	FVector _cam = cameraTransform->GetComponentLocation();
//	FVector _loc = textRender->GetComponentLocation();
//	FRotator _rotator = UKismetMathLibrary::FindLookAtRotation(_cam, _loc);
//	if (_rotator == FRotator(0)) return;
//
//	textRender->SetWorldRotation(_rotator);
//}

void ASpirit::StopAllComponents()
{
	TArray<UActorComponent*> _components;
	GetComponents(_components);
	for (UActorComponent* _comp : _components)
	{

		if (_comp == mesh)continue;
		_comp->SetComponentTickEnabled(false);
		_comp->Deactivate();

		if (UPrimitiveComponent* _prim = Cast<UPrimitiveComponent>(_comp))
		{
			_prim->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
	}
}

//void ASpirit::UpdateText(ESpiritState _state)
//{
//	int32 _index = static_cast<int32>(_state);
//	if (_index < 0 || _index >= statesText.Num()) return;
//
//	textRender->SetText(statesText[_index]);
//	textRender->SetTextRenderColor(colorsText[_index]);
//}

void ASpirit::RegisterFocusPoint_Implementation()
{
	UFocusPointSubsystem* _sub = GetWorld()->GetSubsystem<UFocusPointSubsystem>();
	if (_sub)
	{
		_sub->RegisterFocusPoint(this);
	}
}

void ASpirit::Die()
{
	LOG_CUSTOM("Mort", Red);
	onDestroy.Broadcast();
	TArray<AActor*> _spirits;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpirit::StaticClass(), _spirits);

	int _count = 0;
	
	if (!isTuto)
	{
		

		for (AActor* _actor : _spirits)
		{
			if (!Cast<ABoss>(_actor)&&_actor!=this&&!Cast<ASpirit>(_actor)->isTuto)
				_count++;


		}
		LOG_CUSTOM(FString::FromInt(_count), Red);
		if (_count == 0&& allSpiritCaptureTrigger)
		{
			
			allSpiritCaptureTrigger->Trigger();
		}

	}
	Destroy();

	
}

void ASpirit::SaveDie()
{
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	if (deathSound)
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), deathSound, GetActorLocation(), 0.5f);

	onDeath.Broadcast();
	SUBSYSTEM(UIASubsystem)->OnAIStopChased().Broadcast(Cast<ABoss>(this) != nullptr);
	Destroy();
}
