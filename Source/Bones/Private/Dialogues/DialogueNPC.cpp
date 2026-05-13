#include "DialogueNPC.h"
#include "DialogueManager.h"
#include "DialogueSession.h"
#include "DialogueWidget.h"
#include "GameFramework/PlayerController.h"
#include "Quests/QuestManager.h"

ADialogueNPC::ADialogueNPC()
{
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void ADialogueNPC::BeginPlay()
{
    Super::BeginPlay();
}

void ADialogueNPC::StartDialogue(APlayerController* PlayerController)
{
    if (!PlayerController || !DialogueWidgetClass) return;
    
    if (!QuestNPC_ID.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("StartDialogue: NPC_ID=%s"), *QuestNPC_ID);
        if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
        {
            QM->OnTalkToNPC(QuestNPC_ID);
        }
    }

    UDialogueManager* Manager = GetGameInstance()->GetSubsystem<UDialogueManager>();
    if (!Manager) return;

    UDialogueSession* Session = Manager->CreateSession(DialogueID);
    if (!Session) return;

    UDialogueWidget* Widget = CreateWidget<UDialogueWidget>(PlayerController, DialogueWidgetClass);
    if (!Widget) return;

    Widget->SetDialogueSession(Session);
    Widget->AddToViewport();

    FInputModeGameAndUI InputMode;
    InputMode.SetWidgetToFocus(Widget->TakeWidget());
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PlayerController->SetInputMode(InputMode);
    PlayerController->SetShowMouseCursor(true);
}