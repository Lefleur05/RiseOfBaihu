#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/SplineComponent.h>
#include "SplineSpirit.generated.h"

#define WORLD_SPACE ESplineCoordinateSpace::World

UCLASS()
class ASplineSpirit : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "SplineSpirit|Data") TArray<TEnumAsByte<EObjectTypeQuery>> layersToDetect = {};
	UPROPERTY(EditAnywhere, Category = "SplineSpirit|Debug") bool useDebug = true;
	UPROPERTY(EditAnywhere, Category = "SplineSpirit|Debug") int debugNumber = 10;

	UPROPERTY(EditAnywhere, Category = "SplineSpirit") float zOffsetForPlacement = 100.0f;
	UPROPERTY(EditAnywhere, Category = "SplineSpirit") int pointToShow = 0;
	UPROPERTY(EditAnywhere, Category = "SplineSpirit") float stepToAdapt = 100.0f;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "SplineSpirit|Data") TObjectPtr<USplineComponent> splinePath = nullptr;

public:
	FORCEINLINE USplineComponent* GetSpline() { return splinePath; }
	
public:	
	ASplineSpirit();

protected:
	virtual void BeginPlay() override;

	void DebugPath();

	UFUNCTION(CallInEditor, Category = "SplineSpirit") void AdaptToLandscape();
	UFUNCTION() FVector GetLocationByImpactPoint(FVector _location);

	//virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	//virtual void PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent) override;
	void ClampPointToShow();
	UFUNCTION(CallInEditor, Category = "SplineSpirit") void RefineSplineAtPoint();
	UFUNCTION(CallInEditor, Category = "SplineSpirit") void RefineAllSpline();
	UFUNCTION(CallInEditor, Category = "SplineSpirit") void RefineAllSplineOtherMethod();
};