#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Nodes/BaseNode.h"
#include "Lilypad.generated.h"

class APlayerCharacter;

UCLASS()
class ALilypad : public AActor
{
	GENERATED_BODY()

    UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
    UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent> bounceTrigger;
    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Vertical strength that the player will receive when colliding with the bounce")) float verticalBounceStrength = 800.0f;

    UPROPERTY(VisibleAnywhere) FTimerHandle handle;
    float firstVerticalVounceStrenght;
	
public:	
	ALilypad();

protected:
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
    UFUNCTION() void OnOverlapBeginLilypad(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
    void LaunchPlayer(APlayerCharacter* _character);

private:
    void RetriggerBounce();

};
