#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nodes/BaseNode.h"
#include "../IA/InteractableInterface.h"
#include <Components/SphereComponent.h>
#include <Widget/PanoramaUserWidget.h>
#include <Runtime/CinematicCamera/Public/CameraRig_Rail.h>
#include "Panorama.generated.h"

class APlayerCharacter;
class UCameraPlayerComponent;

UCLASS()
class APanorama : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTriggered);

protected:
	UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<USphereComponent> sphereCollision = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable) FOnTriggered onTriggered;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Color of the niagara"), BlueprintReadOnly) FLinearColor color = FLinearColor::White;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Widget to create")) TSubclassOf<UPanoramaUserWidget> widgetToCreate = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Animation Rail")) TArray<TObjectPtr<ACameraRig_Rail>> cinematicRails;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Animation time")) float cinematicTimeToComplete = 8.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when starting the cinematic")) TObjectPtr<ABaseNode> startCinematicNode = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when starting the cinematic")) TObjectPtr<ABaseNode> endCinematicNode = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Should the panorama skip automatically at the end")) bool autoSkip = false;

	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool isPlayerInRange = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) bool wasTriggered = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs", BlueprintReadWrite) TObjectPtr<UPanoramaUserWidget> widgetReference = nullptr;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") float progress = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") bool doOnce = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") bool ended = false;
	UPROPERTY(VisibleAnywhere, Category = "Debugs") bool skipEnded = true;

	UPROPERTY() TObjectPtr<APlayerCharacter> player = nullptr;
	UPROPERTY() TObjectPtr<UCameraPlayerComponent> cam = nullptr;

public:
	APanorama();

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION() void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable) void TriggerPanorama();
	UFUNCTION(BlueprintCallable) void EndPanorama();
	UFUNCTION(BlueprintCallable) void ResetPanorama();
	void Interact_Implementation() override;
};
