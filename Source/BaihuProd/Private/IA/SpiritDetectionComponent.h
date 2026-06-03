#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpiritDetectionComponent.generated.h"

class ASpirit;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class USpiritDetectionComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStartFlee, bool, _needReverse);
	UPROPERTY(BlueprintAssignable, BlueprintType) FOnStartFlee onStartFlee;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStopFlee);
	FOnStopFlee onStopFlee;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<ASpirit> owner = nullptr;
	UPROPERTY(EditAnywhere) float detectionRadius = 0.0f;
	UPROPERTY(EditAnywhere) TArray<TEnumAsByte<EObjectTypeQuery>> toDetect = {};
	UPROPERTY(EditAnywhere) bool canDetect = true;

	UPROPERTY(EditAnywhere) float minDirChangeDelay = 0.25f;
	 float currentTimeDirChange = 0;

public:
	FOnStartFlee& GetOnStartFlee() { return onStartFlee; }
	FOnStopFlee& GetOnStopFlee() { return onStopFlee; }
	UFUNCTION(BlueprintCallable) void SetCanDetect(bool _detect) { canDetect = _detect; }

public:	
	USpiritDetectionComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitParameter();
	UFUNCTION() void TryDetect(float DeltaTime);
};