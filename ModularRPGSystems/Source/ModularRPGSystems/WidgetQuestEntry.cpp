// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetQuestEntry.h"
#include "QuestSubsystem.h"
#include "QuestDefinition.h"
#include "Components/TextBlock.h"

void UWidgetQuestEntry::SetQuest(const FActiveQuest& Quest)
{
	if (!Quest.Definition) return;
	QuestTag = Quest.Definition->QuestTag;

	if (TitleText)
	{
		FString Title = Quest.Definition->DisplayName.ToString();
		if (Quest.bCompleted)
		{
			Title += TEXT(" (done)");
		}
		TitleText->SetText(FText::FromString(Title));
	}
}

void UWidgetQuestEntry::NativeOnHovered()
{
	Super::NativeOnHovered();
	OnEntryFocused.ExecuteIfBound(QuestTag);
}

void UWidgetQuestEntry::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	OnEntryFocused.ExecuteIfBound(QuestTag);
}