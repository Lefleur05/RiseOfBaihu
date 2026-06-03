
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Spirit.h"
#include "Boss.generated.h"

class UStaminaComponent;
UCLASS()
class ABoss : public ASpirit
{
	GENERATED_BODY()
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHit);
	UPROPERTY(BlueprintReadWrite, BlueprintAssignable) FOnHit onHit;
	UPROPERTY(EditAnywhere,BlueprintReadWrite) TObjectPtr<UStaminaComponent> stamina = nullptr;


private:
	UPROPERTY(EditAnywhere) TSubclassOf<AActor> actor = nullptr;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<AActor>> pointsOfInterest = {};
	UPROPERTY(VisibleAnywhere) TObjectPtr<AActor> currentPointOfInterest = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<USoundBase> hurtSound = nullptr;


	UPROPERTY()FTimerHandle breakTimer;
	UPROPERTY()FTimerHandle getInterestPointTImer;
	UPROPERTY(EditAnywhere)float breakTime=5.0f;


	UPROPERTY(EditAnywhere) int healthPoint = 4;
	//UPROPERTY(VisibleAnywhere) bool canBeHit = false;
	UPROPERTY(EditAnywhere) bool canBeHit = false;

	UPROPERTY(EditAnywhere,Category = "Knockback")float  knockbackPower = 500;
	UPROPERTY(VisibleAnywhere, Category = "Knockback") float knockbackTime = 1.5;
	UPROPERTY(VisibleAnywhere, Category = "Knockback") float knockbackCurrentTime = 0.0;
	UPROPERTY(VisibleAnywhere, Category = "Knockback") bool canKnowBack = true;
	UPROPERTY(VisibleAnywhere, Category = "Knockback") bool takeaBreak = false;
	
public:
	UFUNCTION(BlueprintCallable) AActor* GetCurrentPOI() { return currentPointOfInterest; }
	UFUNCTION(BlueprintCallable) void SetCanBeHit(bool _hit) { canBeHit = _hit; }
	UFUNCTION(BlueprintCallable) bool GetCanBeHit() { return canBeHit; }
	UFUNCTION(BlueprintCallable) bool GetTakeBreak() { return takeaBreak; }
	UFUNCTION() FOnHit& GetOnHit() { return onHit; }

public:	
	ABoss();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	UFUNCTION(CallInEditor) void AddNewPointOfInterest();
	UFUNCTION(CallInEditor) void ClearPoints();
	UFUNCTION(BlueprintCallable) void GetRandomPointOfInterest();
	UFUNCTION(BlueprintCallable)bool CheckIsAtDestination();
	virtual void CustomOnContact(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)override;
	virtual void OnContact() override;
	void UpdateHealth();
	virtual void Tick(float DeltaTime) override;
public:
	UFUNCTION(BlueprintCallable) void TakeABreak(bool _break);

};