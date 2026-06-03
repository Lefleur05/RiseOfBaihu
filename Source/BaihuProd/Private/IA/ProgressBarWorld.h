// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProgressBarWorld.generated.h"


class UProgressBarWidget;
class APlayerCharacter;
class UWidgetComponent;
class UProgressBarWidget;
UCLASS()
class AProgressBarWorld : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)TObjectPtr<UWidgetComponent>widget;
	UPROPERTY(EditAnywhere)TObjectPtr<AActor>player;
	UPROPERTY(EditAnywhere)TSubclassOf<UProgressBarWidget>progressBarClass;
	UPROPERTY(EditAnywhere)TObjectPtr<UProgressBarWidget>progressBar;
	float percent;

public:
	void SetPercent(float _percent) { percent = _percent; }
	
public:	
	// Sets default values for this actor's properties
	AProgressBarWorld();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
