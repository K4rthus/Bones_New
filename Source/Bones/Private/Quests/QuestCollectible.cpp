#include "QuestCollectible.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Quests/QuestManager.h"
#include "Quests/QuestStructs.h"
#include "GameFramework/PlayerController.h"

AQuestCollectible::AQuestCollectible()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerZone"));
	TriggerZone->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TriggerZone->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerZone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerZone->SetBoxExtent(FVector(50.0f));
	RootComponent = TriggerZone;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false);
	Mesh->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	TriggerZone->OnComponentBeginOverlap.AddDynamic(this, &AQuestCollectible::OnOverlapBegin);
}

void AQuestCollectible::BeginPlay()
{
	Super::BeginPlay();

	if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
	{
		QM->OnQuestStarted.AddDynamic(this, &AQuestCollectible::OnQuestStarted);
		QM->OnQuestCompleted.AddDynamic(this, &AQuestCollectible::OnQuestCompleted);
	}

	UpdateActiveState();
}

void AQuestCollectible::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
	{
		QM->OnQuestStarted.RemoveDynamic(this, &AQuestCollectible::OnQuestStarted);
		QM->OnQuestCompleted.RemoveDynamic(this, &AQuestCollectible::OnQuestCompleted);
	}
	Super::EndPlay(EndPlayReason);
}

void AQuestCollectible::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
									   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
									   bool bFromSweep, const FHitResult& SweepResult)
{
	if (QuestItemID.IsEmpty() || !OtherActor) return;
	if (!bIsActive) return;
	
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC || OtherActor != PC->GetPawn()) return;
	
	if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
	{
		TArray<FQuestProgress> ActiveQuests = QM->GetActiveQuests();
		bool bValid = false;
		for (const FQuestProgress& Progress : ActiveQuests)
		{
			if (Progress.bCompleted || Progress.bReadyToTurnIn) continue;
			const FQuestData* Data = QM->GetQuestData(Progress.QuestID);
			if (!Data) continue;
			for (const FQuestObjective& Obj : Data->Objectives)
			{
				if (Obj.Type == EQuestObjectiveType::Collect && Obj.TargetID == QuestItemID)
				{
					bValid = true;
					break;
				}
			}
			if (bValid) break;
		}
		if (!bValid) return;

		QM->OnItemCollected(QuestItemID);
	}

	OnCollected();
	Destroy();
}

void AQuestCollectible::OnQuestStarted(const FString& QuestID)
{
	UpdateActiveState();
}

void AQuestCollectible::OnQuestCompleted(const FString& QuestID)
{
	UpdateActiveState();
}

void AQuestCollectible::UpdateActiveState()
{
	bIsActive = false;
	if (QuestItemID.IsEmpty()) return;

	if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
	{
		TArray<FQuestProgress> ActiveQuests = QM->GetActiveQuests();
		for (const FQuestProgress& Progress : ActiveQuests)
		{
			if (Progress.bCompleted || Progress.bReadyToTurnIn) continue;
			const FQuestData* Data = QM->GetQuestData(Progress.QuestID);
			if (!Data) continue;
			for (const FQuestObjective& Obj : Data->Objectives)
			{
				if (Obj.Type == EQuestObjectiveType::Collect && Obj.TargetID == QuestItemID)
				{
					bIsActive = true;
					break;
				}
			}
			if (bIsActive) break;
		}
	}
	
	if (Mesh)
	{
		Mesh->SetVisibility(bIsActive);
	}
	if (TriggerZone)
	{
		TriggerZone->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}
}