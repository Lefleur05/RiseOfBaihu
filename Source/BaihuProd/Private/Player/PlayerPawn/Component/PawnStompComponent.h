#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "PlayerPawnMovementComponent.h"
#include "../../DataAsset/StompDataAsset.h"
#include "PawnStompComponent.generated.h"

class APlayerPawn;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UPawnStompComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerPawn> pawn = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPlayerPawnMovementComponent> playerMovement = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UStompDataAsset> dataAsset = nullptr;

	UPROPERTY(EditAnywhere, Category = "Stomp") bool canStomp = true;
	UPROPERTY(EditAnywhere, Category = "Stomp") bool inStomp = false;
	UPROPERTY(EditAnywhere, Category = "Stomp") FVector lastVelocityForStomp = FVector(0.0f);

public:
	FORCEINLINE bool GetInStomp() { return inStomp; }
	FORCEINLINE void SetInStomp(bool _inStomp) { inStomp = _inStomp; }

public:
	UPawnStompComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Init();

public:
	void StartStomp();

private:
	void UpdateStomp();
};