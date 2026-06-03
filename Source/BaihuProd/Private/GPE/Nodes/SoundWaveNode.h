#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "SoundWaveNode.generated.h"

UCLASS()
class ASoundWaveNode : public ABaseNode
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "The sound wave to play"))
	TObjectPtr<USoundWave> soundWave = nullptr;

public:
	virtual void Trigger() override;
};
