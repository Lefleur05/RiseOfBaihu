#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UIManagerSubsystem.generated.h"

UCLASS()
class UUIManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere) TObjectPtr<UUserWidget> currentWidget = nullptr;

public:
	UFUNCTION(BlueprintCallable) void OpenWidget(UUserWidget* _widget, int _zIndex);

};
