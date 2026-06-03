#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GlobalBlueprintFunctionLibrary.generated.h"

UENUM(BlueprintType)
enum class ELastInputType : uint8
{
	KeyboardMouse UMETA(DisplayName = "Keyboard/Mouse"),
	Gamepad UMETA(DisplayName = "Gamepad"),
	Unknown UMETA(DisplayName = "Unknown")
};

UCLASS()
class UGlobalBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	static ELastInputType lastInputType;

public:
	UFUNCTION(BlueprintCallable, Category = "Input") static ELastInputType GetLastInputType();
	UFUNCTION(BlueprintCallable, Category = "Input") static void RegisterInputEvent(bool _isGamepad);
	UFUNCTION(BlueprintCallable, Category = "Clipboard") static void SetToClipboard(FString _text);
	UFUNCTION(BlueprintCallable, Category = "PSO Compilation") static int32 GetRemainingShaders();
	UFUNCTION(BlueprintCallable, Category = "PSO Compilation") static void CompilePSO();
};
