#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MaskAttack.generated.h"

class ASpirit;
class AProjectileSpirit;
class AObstacleSpirit;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UMaskAttack : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY() TObjectPtr<ASpirit> owner = nullptr;

	UPROPERTY(EditAnywhere, Category = "Projectile Attack") TSubclassOf<AProjectileSpirit> projectileRef = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Projectile Attack") TObjectPtr<AProjectileSpirit> projectileObj = nullptr;
	UPROPERTY(EditAnywhere, Category = "Projectile Attack") float projectileSpeed = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Obstacle Attack") TSubclassOf<AObstacleSpirit> obstacleRef = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Obstacle Attack") TArray<TObjectPtr<AObstacleSpirit>> obstaclesObj = {};

	UPROPERTY(EditAnywhere, Category = "Timer Settings") float firstAttackTimerDelay = 5.0f;
	UPROPERTY(EditAnywhere, Category = "Timer Settings", meta=(ClampMin = 0.0f, ClampMax = 5.0f)) float otherAttackTimerMinimum = 5.0f;
	UPROPERTY(EditAnywhere, Category = "Timer Settings", meta=(ClampMin = 5.0f, ClampMax = 10.0f)) float otherAttackTimerMaximum = 10.0f;
	UPROPERTY() FTimerHandle firstAttackHandle;
	UPROPERTY() FTimerHandle otherAttackHandle;

	UPROPERTY(VisibleAnywhere)bool useAnimation = false;
	// Timer principale pour lancer la premiere attack aleatoire 
	// Ensuite timer aleatoire pour lancer des attack random
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttack);
	UPROPERTY(BlueprintReadWrite, BlueprintAssignable) FOnAttack onAttack;
public:
	FORCEINLINE FOnAttack& OnAttack() { return onAttack; }


public:	
	UMaskAttack();

private:
	void InitBind();
	UFUNCTION() void StartAttackPattern(bool _needReverse);
	UFUNCTION() void StopAttackPattern();
	void ChooseAttack();
	void LaunchRandomAttackTimer();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void SpawnObstacle();
	UFUNCTION(BlueprintCallable)void ShootProjectile();	
	UFUNCTION() void DestroyAllObstacles();
};