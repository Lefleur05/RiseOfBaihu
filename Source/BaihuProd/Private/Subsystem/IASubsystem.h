#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IASubsystem.generated.h"

UCLASS()
class UIASubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAIChased, bool, _isTurtle);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAIStopChased, bool, _isTurtle);

protected:
	UPROPERTY(EditAnywhere, BlueprintAssignable, BlueprintReadWrite) FOnAIChased onAIChased;
	UPROPERTY(EditAnywhere, BlueprintAssignable, BlueprintReadWrite) FOnAIStopChased onAIStopChased;

public:
	FORCEINLINE FOnAIChased& OnAIChased() { return onAIChased; };
	FORCEINLINE FOnAIStopChased& OnAIStopChased() { return onAIStopChased; };

};
