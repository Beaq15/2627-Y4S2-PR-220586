// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetQuestLogScreen.h"
#include "WidgetQuestEntry.h"
#include "QuestSubsystem.h"
#include "QuestDefinition.h"
#include "QuestObjective.h"
#include "ItemRegistrySubsystem.h"
#include "ItemDefinition.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"
#include "Input/UIActionBindingHandle.h"
#include "Components/VerticalBoxSlot.h"

void UWidgetQuestLogScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	Rebuild();
}

void UWidgetQuestLogScreen::Rebuild()
{
	if (!QuestList || !DetailsText || !EntryClass) return;
	QuestList->ClearChildren();
	SelectedEntry = nullptr;

	UGameInstance* GI = GetGameInstance();
	const UQuestSubsystem* Quests = GI ? GI->GetSubsystem<UQuestSubsystem>() : nullptr;
	if (!Quests) return;

	FGameplayTag FirstTag;
	UWidgetQuestEntry* FirstEntry = nullptr;
	for (const FActiveQuest& Quest : Quests->GetActiveQuests())
	{
		if (!Quest.Definition) continue;

		UWidgetQuestEntry* Entry = CreateWidget<UWidgetQuestEntry>(this, EntryClass);
		Entry->SetQuest(Quest);
		Entry->OnEntryFocused.BindUObject(this, &UWidgetQuestLogScreen::HandleEntryFocused, Entry);

		if (UVerticalBoxSlot* BoxSlot = QuestList->AddChildToVerticalBox(Entry))
		{
			BoxSlot->SetPadding(FMargin(0.f, EntrySpacing * 0.5f));
		}

		if (!FirstTag.IsValid())
		{
			FirstTag = Quest.Definition->QuestTag;
			FirstEntry = Entry;
		}
	}

	if (FirstTag.IsValid())
	{ 
		HandleEntryFocused(FirstTag, FirstEntry);
	}
	else
	{
		DetailsText->SetText(FText::FromString(TEXT("No quests yet.")));
	}
}

void UWidgetQuestLogScreen::ShowDetails(const FGameplayTag& QuestTag)
{
	if (!DetailsText) return;

	UGameInstance* GI = GetGameInstance();
	const UQuestSubsystem* Quests = GI ? GI->GetSubsystem<UQuestSubsystem>() : nullptr;
	if (!Quests) return;

	for (const FActiveQuest& Quest : Quests->GetActiveQuests())
	{
		if (!Quest.Definition || Quest.Definition->QuestTag != QuestTag) continue;

		TArray<FString> Lines;
		Lines.Add(Quest.Definition->DisplayName.ToString());
		Lines.Add(Quest.Definition->Description.ToString());
		Lines.Add(TEXT(""));

		for (int32 i = 0; i < Quest.Definition->Objectives.Num(); ++i)
		{
			const UQuestObjective* Objective = Quest.Definition->Objectives[i];
			if (!Objective) continue;
			const int32 Progress = Quest.Progress.IsValidIndex(i) ? Quest.Progress[i] : 0;
			Lines.Add(FString::Printf(TEXT("%s  %d/%d"),
				*Objective->Description.ToString(), Progress, Objective->GetRequiredAmount()));
		}

		if (Quest.Definition->Rewards.Num() > 0)
		{
			Lines.Add(TEXT(""));
			Lines.Add(TEXT("Rewards:"));
			UItemRegistrySubsystem* Items = UItemRegistrySubsystem::Get(this);
			for (const FQuestReward& Reward : Quest.Definition->Rewards)
			{
				const UItemDefinition* Item = Items ? Items->FindItem(Reward.ItemTag) : nullptr;

				FString Name = Item ? Item->DisplayName.ToString() : FString();
				if (Name.IsEmpty())
				{
					Name = Reward.ItemTag.ToString();
				}

				Lines.Add(FString::Printf(TEXT("%d x %s"), Reward.Count, *Name));
			}
		}

		DetailsText->SetText(FText::FromString(FString::Join(Lines, TEXT("\n"))));
		return;
	}
}

UWidget* UWidgetQuestLogScreen::NativeGetDesiredFocusTarget() const
{
	return QuestList ? QuestList->GetChildAt(0) : nullptr;
}

TOptional<FUIInputConfig> UWidgetQuestLogScreen::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UWidgetQuestLogScreen::HandleEntryFocused(const FGameplayTag& QuestTag, UWidgetQuestEntry* FocusedEntry)
{
	if (UWidgetQuestEntry* Previous = SelectedEntry.Get())
	{
		if (Previous != FocusedEntry)
		{
			Previous->SetIsSelected(false, false);
		}
	}
	SelectedEntry = FocusedEntry;
	if (FocusedEntry)
	{
		FocusedEntry->SetIsSelected(true, false);
	}
	ShowDetails(QuestTag);
}