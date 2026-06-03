// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "DialogWidget.generated.h"

/**
 * 
 */
UCLASS()
class UDialogWidget : public UUserWidget
{
	GENERATED_BODY()
	
    public:

        UPROPERTY(meta = (BindWidget)) UTextBlock* nameCharacter;
        UPROPERTY(meta = (BindWidget)) UTextBlock* textDialog;

        UFUNCTION(BlueprintCallable) void ShowDialog(const FText& _nameCharacter,const FText& _textDialog,float _displayTime);
        void HideDialog();

    protected:
        virtual void NativeDestruct() override;
        FTimerHandle DialogTimerHandle;


};
