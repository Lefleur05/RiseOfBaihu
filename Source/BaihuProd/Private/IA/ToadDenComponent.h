// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


#include "ToadDenComponent.generated.h"

class ASpiritDen;
class ABaseNode;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UToadDenComponent : public UActorComponent
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeToTrigger = nullptr;

	UPROPERTY()TObjectPtr<ASpiritDen>ownerRef;
	
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the artifact")) TObjectPtr<ABaseNode> nodeOnNotFinish = nullptr;

	

public:	
	// Sets default values for this component's properties
	UToadDenComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	void Init();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION() void OnInteract();
	UFUNCTION() void OnSpiritCapture();
};
