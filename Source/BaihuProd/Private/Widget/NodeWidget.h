#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NodeWidget.generated.h"

UCLASS()
class UNodeWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite) FString text = "";
	UPROPERTY(EditAnywhere, Category = "Settings", BlueprintReadWrite) TObjectPtr<UTexture2D> texture = nullptr;
	
public:
	FORCEINLINE FString GetText() const { return text; }
	FORCEINLINE void SetText(const FString& _text) { text = _text; }
	FORCEINLINE TObjectPtr<UTexture2D> GetTexture() const { return texture; }
	FORCEINLINE void SetTexture(TObjectPtr<UTexture2D> _texture) { texture = _texture; }
};
