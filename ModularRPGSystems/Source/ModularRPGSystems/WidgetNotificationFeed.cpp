// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetNotificationFeed.h"
#include "WidgetNotificationItem.h"
#include "QuestSubsystem.h"
#include "Components/VerticalBox.h"
#include "Engine/GameInstance.h"

void UWidgetNotificationFeed::NativeConstruct()
{
	Super::NativeConstruct();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UQuestSubsystem* Quests = GI->GetSubsystem<UQuestSubsystem>())
		{
			Quests->OnQuestStarted.AddUniqueDynamic(this, &UWidgetNotificationFeed::HandleQuestStarted);
			Quests->OnQuestCompleted.AddUniqueDynamic(this, &UWidgetNotificationFeed::HandleQuestCompleted);
		}
	}
}

void UWidgetNotificationFeed::NativeDestruct()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UQuestSubsystem* Quests = GI->GetSubsystem<UQuestSubsystem>())
		{
			Quests->OnQuestStarted.RemoveDynamic(this, &UWidgetNotificationFeed::HandleQuestStarted);
			Quests->OnQuestCompleted.RemoveDynamic(this, &UWidgetNotificationFeed::HandleQuestCompleted);
		}
	}
	Super::NativeDestruct();
}

void UWidgetNotificationFeed::HandleQuestStarted(FGameplayTag QuestTag)
{
	AddMessage(FText::FromString(FString::Printf(TEXT("Quest started: %s"), *GetQuestName(QuestTag).ToString())));
}

void UWidgetNotificationFeed::HandleQuestCompleted(FGameplayTag QuestTag)
{
	AddMessage(FText::FromString(FString::Printf(TEXT("Quest completed: %s"), *GetQuestName(QuestTag).ToString())));
}

FText UWidgetNotificationFeed::GetQuestName(const FGameplayTag& QuestTag) const
{
	if (const UGameInstance* GI = GetGameInstance())
	{
		if (const UQuestSubsystem* Quests = GI->GetSubsystem<UQuestSubsystem>())
		{
			for (const FActiveQuest& Quest : Quests->GetActiveQuests())
			{
				if (Quest.Definition && Quest.Definition->QuestTag == QuestTag)
				{
					return Quest.Definition->DisplayName;
				}
			}
		}
	}
	return FText::FromName(QuestTag.GetTagName());
}

void UWidgetNotificationFeed::AddMessage(const FText& Message)
{
	if (!MessageBox || !ItemClass) return;

	while (MessageBox->GetChildrenCount() >= MaxMessages)
	{
		MessageBox->RemoveChildAt(0);
	}

	if (UWidgetNotificationItem* Item = CreateWidget<UWidgetNotificationItem>(this, ItemClass))
	{
		Item->SetMessage(Message, MessageLifetime);
		MessageBox->AddChildToVerticalBox(Item);
	}
}