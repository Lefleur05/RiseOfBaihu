// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/DialogWidget.h"
#include "TimerManager.h"
#include "DialogWidget.h"

/// <summary>
/// Open dialog UI
/// </summary>
/// <param name="_nameCharacter">Name of the character</param>
/// <param name="_textDialog">Text of the Dialog</param>
/// <param name="_displayTime">Time who the dialog is displayed</param>
void UDialogWidget::ShowDialog(const FText& _nameCharacter, const FText& _textDialog, float _displayTime)
{
    if (!textDialog || !nameCharacter) return;

    nameCharacter->SetText(_nameCharacter);
    textDialog->SetText(_textDialog);

    SetVisibility(ESlateVisibility::Visible);

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(DialogTimerHandle);
        GetWorld()->GetTimerManager().SetTimer(
            DialogTimerHandle,
            this,
            &UDialogWidget::HideDialog,
            _displayTime,
            false
        );
    }
}

/// <summary>
/// Clear Timer on destruct
/// </summary>
void UDialogWidget::NativeDestruct()
{
    Super::NativeDestruct();

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(DialogTimerHandle);
    }
}

/// <summary>
/// Remove dialog
/// </summary>
void UDialogWidget::HideDialog()
{
    RemoveFromParent();
}