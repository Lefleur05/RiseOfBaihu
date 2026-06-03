// Fill out your copyright notice in the Description page of Project Settings.


#include "GPE/WindHunt.h"
#include "NiagaraFunctionLibrary.h"
#include <Kismet/KismetMathLibrary.h>
#include "Utility.h"

AWindHunt::AWindHunt()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");

	spline = CreateDefaultSubobject<USplineComponent>("Spline");
	spline->SetupAttachment(RootComponent);

	endBox = CreateDefaultSubobject<UBoxComponent>("EndBox");
	endBox->SetupAttachment(RootComponent);
}

void AWindHunt::BeginPlay()
{
	Super::BeginPlay();
	Init();
	endBox->OnComponentBeginOverlap.AddDynamic(this, &AWindHunt::OnEndBoxBeginOverlap);
}

/// <summary>
/// Set All SplinePoint in a array
/// SetPosition of the box at the end of the spline
/// Spawn all niagara between each splinePoint
/// Set the event of the endBox
/// </summary>
void AWindHunt::Init() {
	if (!spline) return;
	ResetAllAray();
	const int _count = spline->GetNumberOfSplinePoints();
	for (int _i = 0; _i < _count; _i++)
	{
		allPoints.Add(spline->GetSplinePointAt(_i, ESplineCoordinateSpace::World));
	}

	SetPositionEndBox();
	SpawnAllNiagara();

}

/// <summary>
/// SetPosition of the box at the end of the spline
/// </summary>
void AWindHunt::SetPositionEndBox()
{
	FSplinePoint _lastPoint = spline->GetSplinePointAt(allPoints.Num(), ESplineCoordinateSpace::World);
	FVector _position = _lastPoint.Position;
	endBox->SetWorldLocation(_position);


}

/// <summary>
/// Spawn all niagara between each splinePoint
/// </summary>
void AWindHunt::SpawnAllNiagara()
{

	const int _count = allPoints.Num();
	for (int _i = 0; _i < _count; _i++)
	{
		//allPoints.Add(spline->GetSplinePointAt(_i, ESplineCoordinateSpace::World));
		if (_i + 1 >= _count)
			continue;

		FVector _location = spline->GetSplinePointAt(_i, ESplineCoordinateSpace::World).Position;
		TObjectPtr<UNiagaraComponent> _currentNiagara = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, niagaraToSpawn, _location, FRotator::ZeroRotator, FVector(1));

		FVector _nextlocation = spline->GetSplinePointAt(_i + 1, ESplineCoordinateSpace::World).Position;
		FVector _dir = _nextlocation - _location;
		_dir.Normalize();
		FVector _windDirection = _dir * windForce;
		_currentNiagara->SetVectorParameter(FName(TEXT("WindDirection")), _windDirection);

		_currentNiagara->SetFloatParameter(FName(TEXT("Height")), capsuleHeight);

		FVector _capsuleLocation = FMath::Lerp(_location, _nextlocation, capsuleLocationOnSpline);

		_currentNiagara->SetVectorParameter(FName(TEXT("CapsulePosition")), _capsuleLocation);

		FRotator _lookAt = UKismetMathLibrary::FindLookAtRotation(_location, _nextlocation);
		_currentNiagara->SetVectorParameter(FName(TEXT("CapsuleRotate")), _lookAt.Vector());
		_currentNiagara->SetFloatParameter(FName(TEXT("CapsuleRadius")), capsuleRadius);

		allNiagara.Add(_currentNiagara);

	}
}

void AWindHunt::OnEndBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Triggered();
}

void AWindHunt::Triggered()
{
	if (nodeToTrigger)
		nodeToTrigger->Trigger();

	const int _count = allNiagara.Num();
	for (int _i = 0; _i < _count; _i++)
	{
		allNiagara[_i]->DestroyComponent();
	}
	onWindHuntEvent.Broadcast();
	// Destroy();
}

void AWindHunt::ShowDebugCapsuleNiagara()
{
	if (!spline) return;

	const int _count = spline->GetNumberOfSplinePoints();
	if (_count < 2) return;

	for (int i = 0; i < _count - 1; i++)
	{
		const FVector _locationA = spline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
		const FVector _locationB = spline->GetLocationAtSplinePoint(i + 1, ESplineCoordinateSpace::World);

		const FVector _capsulePos = FMath::Lerp(_locationA, _locationB, capsuleLocationOnSpline);

		FVector _dir = _locationB - _locationA;
		if (_dir.IsNearlyZero()) continue;
		_dir.Normalize();

		FQuat _capsuleQuat = FRotationMatrix::MakeFromZ(_dir).ToQuat();

		DrawDebugCapsule(
			GetWorld(),
			_capsulePos,
			capsuleHeight / 2,
			capsuleRadius,
			_capsuleQuat,
			FColor::Cyan,
			false,
			debugDuration,
			0,
			2.f
		);
	}
}

void AWindHunt::RespawnAllNiagara()
{
	Init();

}

void AWindHunt::DestroyAllNiagara()
{
	ResetAllAray();
}

void AWindHunt::ResetAllAray()
{
	allPoints.Empty();

	const int _countAllNiagara = allNiagara.Num();
	if (_countAllNiagara > 0) {
		for (int _i = 0; _i < _countAllNiagara; _i++)
		{
			if (allNiagara[_i])
				allNiagara[_i]->DestroyComponent();
		}
	}
	allNiagara.Empty();
}
