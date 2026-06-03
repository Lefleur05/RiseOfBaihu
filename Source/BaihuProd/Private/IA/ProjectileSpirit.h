#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <NiagaraComponent.h>
#include "ProjectileSpirit.generated.h"

UCLASS()
class AProjectileSpirit : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UNiagaraComponent> fx = nullptr;

	UPROPERTY(EditAnywhere) TObjectPtr<AActor> target = nullptr;
	UPROPERTY(EditAnywhere) float speed = 150.0f;

	UPROPERTY(EditAnywhere) float lifeSpan = 15.0f;

public:	
	AProjectileSpirit();
	void SetTarget(AActor* _target); // Target should be player character
	void SetSpeed(float _speed);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void MoveToTarget(float _delta);
	UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


public:
	void DestroyedByShield();
};