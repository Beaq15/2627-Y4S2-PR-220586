// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetQuestTracker.h"
#include "QuestSubsystem.h"
#include "QuestDefinition.h"
#include "QuestObjective.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"

void UWidgetQuestTracker::NativeConstruct()
{
	Super::NativeConstruct();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UQuestSubsystem* Quests = GI->GetSubsystem<UQuestSubsystem>())
		{
			Quests->OnQuestStarted.AddUniqueDynamic(this, &UWidgetQuestTracker::HandleQuestStarted);
			Quests->OnObjectiveProgressed.AddUniqueDynamic(this, &UWidgetQuestTracker::HandleObjectiveProgressed);
			Quests->OnQuestCompleted.AddUniqueDynamic(this, &UWidgetQuestTracker::HandleQuestCompleted);
			Quests->OnQuestsRestored.AddUniqueDynamic(this, &UWidgetQuestTracker::HandleQuestsRestored);
		}
	}

	Refresh();
}

void UWidgetQuestTracker::NativeDestruct()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UQuestSubsystem* Quests = GI->GetSubsystem<UQuestSubsystem>())
		{
			Quests->OnQuestStarted.RemoveDynamic(this, &UWidgetQuestTracker::HandleQuestStarted);
			Quests->OnObjectiveProgressed.RemoveDynamic(this, &UWidgetQuestTracker::HandleObjectiveProgressed);
			Quests->OnQuestCompleted.RemoveDynamic(this, &UWidgetQuestTracker::HandleQuestCompleted);
			Quests->OnQuestsRestored.RemoveDynamic(this, &UWidgetQuestTracker::HandleQuestsRestored);
		}
	}
	Super::NativeDestruct();
}

void UWidgetQuestTracker::Refresh()
{
	if (!QuestText) return;

	UGameInstance* GI = GetGameInstance();
	const UQuestSubsystem* Quests = GI ? GI->GetSubsystem<UQuestSubsystem>() : nullptr;
	if (!Quests) return;

	TArray<FString> Lines;
	for (const FActiveQuest& Quest : Quests->GetActiveQuests())
	{
		if (Quest.bCompleted || !Quest.Definition) continue;

		Lines.Add(Quest.Definition->DisplayName.ToString());
		for (int32 i = 0; i < Quest.Definition->Objectives.Num(); ++i)
		{
			const UQuestObjective* Objective = Quest.Definition->Objectives[i];
			if (!Objective) continue;

			const int32 Progress = Quest.Progress.IsValidIndex(i) ? Quest.Progress[i] : 0;
			Lines.Add(FString::Printf(TEXT("  %s  %d/%d"),
				*Objective->Description.ToString(), Progress, Objective->GetRequiredAmount()));
		}
	}
	QuestText->SetText(FText::FromString(FString::Join(Lines, TEXT("\n"))));
}

void UWidgetQuestTracker::HandleQuestStarted(FGameplayTag QuestTag) { Refresh(); }

void UWidgetQuestTracker::HandleObjectiveProgressed(FGameplayTag QuestTag, int32 ObjectiveIndex, int32 Progress, int32 Required) { Refresh(); }

void UWidgetQuestTracker::HandleQuestCompleted(FGameplayTag QuestTag) { Refresh(); }

void UWidgetQuestTracker::HandleQuestsRestored() { Refresh(); }