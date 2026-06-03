#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/PointLightComponent.h>
#include "Nodes/BaseNode.h"
#include "SpiritualNode.generated.h"

class ASpiritualArtefact;

UCLASS()
class ASpiritualNode : public AActor
{
	GENERATED_BODY()
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnNodeDestroyed);
	UPROPERTY(BlueprintAssignable, BlueprintType) FOnNodeDestroyed onNodeDestroyed;// event to activate fx when node destroyed
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ToolTip = "This is the linked artefact, it must be set, otherwise it will not work"))
	TObjectPtr< ASpiritualArtefact> artefactRef;// ref to the artefact
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "Node that is optional, you can add one if you want to add a sound (for example) when colliding with the pillar"))
	TObjectPtr<ABaseNode> nodeToTrigger = nullptr;
	UPROPERTY(EditAnywhere) TObjectPtr<UPointLightComponent> glowLight;

public:
	FORCEINLINE FOnNodeDestroyed& OnNodeDestroyed() { return onNodeDestroyed; }

public:
	ASpiritualNode();

protected:
	virtual void BeginPlay() override;
public:
	//Set to the artefact concerned
	void SetSpiritualArtefact(ASpiritualArtefact* _spiritualArtefact);
private:
	void InitNode();
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

protected:
	UFUNCTION(BlueprintCallable) void OnCollided();

};
