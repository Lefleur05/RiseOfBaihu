#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StalkingHint.generated.h"

class UBoxComponent;
class ACharacter;

UCLASS()
class AStalkingHint : public AActor
{
	GENERATED_BODY()

	//UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent> triggerBox;
	UPROPERTY(VisibleAnywhere, Category = "Debug") bool isActive;

public:
	FORCEINLINE bool IsActive() const { return isActive; }
	
public:	
	AStalkingHint();

protected:
	//UFUNCTION() void OnOverlapHintBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
