#include "DialogueWidget.h"
#include "DialogueSession.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "Components/VerticalBoxSlot.h"
#include "OptionButton.h"
#include "Styling/CoreStyle.h"

void UDialogueWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
    if (NPCTextBlock)
        NPCTextBlock->SetText(FText::GetEmpty());
    if (OptionsContainer)
        OptionsContainer->ClearChildren();
}

void UDialogueWidget::SetDialogueSession(UDialogueSession* NewSession)
{
    if (!NewSession) return;
    DialogueSession = NewSession;
    RefreshUI();
}

void UDialogueWidget::RefreshUI()
{
    if (!DialogueSession || DialogueSession->IsDialogueFinished())
    {
        CloseDialogue();
        return;
    }

    FString NpcText = DialogueSession->GetCurrentNPCText();
    TArray<FDialogueOption> Options = DialogueSession->GetAvailableOptions();

    if (NPCTextBlock)
    {
        NPCTextBlock->SetText(FText::FromString(NpcText));
        NPCTextBlock->SetFont(FCoreStyle::GetDefaultFontStyle("Regular", 24));
        NPCTextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    }

    if (OptionsContainer)
    {
        OptionsContainer->ClearChildren();
        FSlateFontInfo ButtonFont = FCoreStyle::GetDefaultFontStyle("Regular", 20);

        for (int32 i = 0; i < Options.Num(); ++i)
        {
            UOptionButton* Button = NewObject<UOptionButton>(this);
            Button->OptionIndex = i;

            UTextBlock* ButtonText = NewObject<UTextBlock>(this);
            ButtonText->SetText(FText::FromString(Options[i].OptionText));
            ButtonText->SetJustification(ETextJustify::Center);
            ButtonText->SetFont(ButtonFont);
            ButtonText->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
            Button->AddChild(ButtonText);

            FButtonStyle Style;
            Style.Normal.TintColor = FSlateColor(FLinearColor(0.9f, 0.9f, 0.9f, 1.0f));
            Style.Hovered.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
            Style.Pressed.TintColor = FSlateColor(FLinearColor(0.7f, 0.7f, 0.7f, 1.0f));
            Button->SetStyle(Style);

            Button->OnOptionClicked.AddDynamic(this, &UDialogueWidget::OnOptionSelected);

            UVerticalBoxSlot* BoxSlot = OptionsContainer->AddChildToVerticalBox(Button);
            if (BoxSlot)
            {
                BoxSlot->SetPadding(FMargin(0.0f, 8.0f, 0.0f, 8.0f));
            }
        }
    }
}

void UDialogueWidget::OnOptionSelected(int32 OptionIndex)
{
    if (DialogueSession)
        DialogueSession->SelectOption(OptionIndex);
    RefreshUI();
}

void UDialogueWidget::CloseDialogue()
{
    OnDialogueClosed.Broadcast();
    
    if (NPCTextBlock)
        NPCTextBlock->SetText(FText::GetEmpty());
    if (OptionsContainer)
        OptionsContainer->ClearChildren();

    DialogueSession = nullptr;
    
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }
}