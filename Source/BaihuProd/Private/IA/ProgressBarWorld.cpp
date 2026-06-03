// Fill out your copyright notice in the Description page of Project Settings.


#include "IA/ProgressBarWorld.h"
#include "../Widget/ProgressBarWidget.h"
#include <Components/WidgetComponent.h>

#include <Kismet/GameplayStatics.h>
#include <Kismet/KismetMathLibrary.h>

// Sets default values
AProgressBarWorld::AProgressBarWorld()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	widget = CreateDefaultSubobject<UWidgetComponent>("Widget");

	widget->SetupAttachment(RootComponent);
	widget->SetWidgetSpace(EWidgetSpace::World);



}

// Called when the game starts or when spawned
void AProgressBarWorld::BeginPlay()
{

	Super::BeginPlay();
	widget->SetWidgetClass(progressBarClass);
	progressBar = Cast<UProgressBarWidget>(widget->GetUserWidgetObject());
	player = UGameplayStatics::GetPlayerCameraManager(this, 0);
}

// Called every frame
void AProgressBarWorld::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetActorRotation(UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), player->GetActorLocation()));
	if(progressBar)
		progressBar->SetPercent(percent);
}

