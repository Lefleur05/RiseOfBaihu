#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GPE/Nodes/BaseNode.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"
#include "SpawnFXOnActorNode.generated.h"

UCLASS()
class ASpawnFXOnActorNode : public ABaseNode
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings") TObjectPtr<AActor> targetedActor = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings") TObjectPtr<UNiagaraSystem> fxToSpawn = nullptr;

	UPROPERTY(VisibleAnywhere) FVector actorLocation;
	UPROPERTY(EditAnywhere) FVector offset;
	
public:
	virtual void BeginPlay() override;
	virtual void Trigger() override;

};
