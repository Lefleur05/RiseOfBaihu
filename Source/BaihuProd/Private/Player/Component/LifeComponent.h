#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/DataAsset/LifeDataAsset.h"
#include "LifeComponent.generated.h"

//DASH APPLY DAMAGE
//STOMP APPLY DAMAGE (MAYBE ?)

class APlayerCharacter;
class UShieldComponent;

class UNiagaraSystem;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ULifeComponent : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLifeAdded, int, lifeAdd);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealing);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDead);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHit);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRespawn);
protected:
	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnDead onDead;
	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnHit onHit;
	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnRespawn onRespawn;
	UPROPERTY(EditAnywhere, BlueprintAssignable) FOnHealing onHealing;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int life = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int maxLife = 4;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<APlayerCharacter> character = nullptr;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UShieldComponent> shieldComponent = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<ULifeDataAsset> dataAsset = nullptr;


	UPROPERTY(EditAnywhere) bool canBeDamaged = true;
	UPROPERTY(VisibleAnywhere) bool isDead = false;

	UPROPERTY(Editanywhere, Category = "FX") TObjectPtr<UNiagaraSystem> healingFX = nullptr;

	UPROPERTY() FTimerHandle invulnerabilityTimer;
	UPROPERTY() FTimerHandle respawnTimer;
	//UPROPERTY(VisibleAnywhere) FOnLifeAdded onLifeAdded;
	//UPROPERTY(VisibleAnywhere) FOnLifeRemoved onLifeRemoved;
public:	
	ULifeComponent();

public:
	FORCEINLINE int GetLife() { return life; };
	FORCEINLINE float GetDelayInvulnerability() { if (!dataAsset) return 0.0f; return dataAsset->delayOfInvulnerability; };
	FORCEINLINE bool IsDead() { return isDead; };
	FORCEINLINE bool isFullLife() { return life >= maxLife; };
	FOnHit& GetOnHit() { return onHit; }
	FOnDead& GetOnDead() { return onDead; }
	FOnRespawn& GetOnRespawn() { return onRespawn; }
	FOnHealing& GetOnHealing() { return onHealing; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
private:
	void Init();

public:
	/// <summary>
	/// Add Life only if life is not superior to maxLife
	/// </summary>
	/// <param name="_damage"></param>
	UFUNCTION(BlueprintCallable) void AddLife(const int _damage = 1);

	/// <summary>
	/// Revome Life until it's inferior to minLife (0) 
	/// </summary>
	/// <param name="_damage"></param>
	UFUNCTION(BlueprintCallable) void RemoveLife(const int _damage = 1);

	/// <summary>
	/// allows you to increase maximum life
	/// </summary>
	/// <param name="_newValue"></param>
	UFUNCTION(BlueprintCallable) void IncreaseMaxLife(const int _newValue = 1);
	UFUNCTION(BlueprintCallable) void LifeRefill();

private:
	/// <summary>
	/// Function that makes the player invulnerable for a certain period of time
	/// </summary>
	void ActiveInvulnerability();
	/// <summary>
	/// Function called when the player dies, and performs actions related to the player's death.
	/// </summary>
	void Dead();
	/// <summary>
	/// Function called when the player takes damage or is healed, this function updates the player's Material.
	/// </summary>
	UFUNCTION(BlueprintCallable) void UpdateLifeUIMaterial();
	/// <summary>
	/// Function called when the player must reappear. It is called by the Dead function after a delay of X.
	/// </summary>
	void Respawn();

	UFUNCTION(CallInEditor)void DebugDamage();

	void HealingFX();

};
