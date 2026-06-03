#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FocusPointInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UFocusPointInterface : public UInterface
{
	GENERATED_BODY()
};

class IFocusPointInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "FocusPoint") void RegisterFocusPoint();

};