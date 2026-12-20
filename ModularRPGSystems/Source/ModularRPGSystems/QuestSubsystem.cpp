// Fill out your copyright notice in the Description page of Project Settings.


#include "QuestSubsystem.h"
#include "GameEventSubsystem.h"
#include "InventoryComponent.h"
#include "QuestObjective.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "QuestRegistrySubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogQuests, Log, All);

void UQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameEventSubsystem>();
	Super::Initialize(Collection);
}

void UQuestSubsystem::Deinitialize()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (UGameEventSubsystem* Events = GameInstance ? GameInstance->GetSubsystem<UGameEventSubsystem>() : nullptr)
	{
		for (const TPair<FGameplayTag, FDelegateHandle>& Pair : Subscriptions)
		{
			Events->Unsubscribe(Pair.Key, Pair.Value);
		}
	}
	Subscriptions.Empty();
	Super::Deinitialize();
}

bool UQuestSubsystem::StartQuest(UQuestDefinition* Quest)
{
	if (!Quest || !Quest->QuestTag.IsValid())
	{
		UE_LOG(LogQuests, Warning, TEXT("StartQuest: quest or its QuestTag is missing"));
		return false;
	}
	if (FindQuestIndex(Quest->QuestTag) != INDEX_NONE)
	{
		UE_LOG(LogQuests, Warning, TEXT("StartQuest: %s was already started"), *Quest->QuestTag.ToString());
		return false;
	}

	FActiveQuest NewQuest;
	NewQuest.Definition = Quest;
	NewQuest.Progress.Init(0, Quest->Objectives.Num());
	Quests.Add(NewQuest);

	SubscribeToObjectiveChannels(Quest);

	UE_LOG(LogQuests, Log, TEXT("Quest started: %s"), *Quest->QuestTag.ToString());
	OnQuestStarted.Broadcast(Quest->QuestTag);
	return true;
}

void UQuestSubsystem::OnGameEvent(const FGameEvent& Event)
{
	TArray<int32> FinishedQuests;

	for (int32 QuestIndex = 0; QuestIndex < Quests.Num(); ++QuestIndex)
	{
		if (Quests[QuestIndex].bCompleted || !Quests[QuestIndex].Definition)
		{
			continue;
		}

		const UQuestDefinition* Definition = Quests[QuestIndex].Definition;
		const FGameplayTag QuestTag = Definition->QuestTag;
		bool bProgressed = false;
		bool bAllDone = true;

		for (int32 i = 0; i < Definition->Objectives.Num(); ++i)
		{
			const UQuestObjective* Objective = Definition->Objectives[i];
			if (!Objective)
			{
				continue;
			}

			const int32 Required = Objective->GetRequiredAmount();

			if (Objective->GetEventChannel() == Event.Channel && Quests[QuestIndex].Progress[i] < Required)
			{
				const int32 Gained = Objective->GetProgressFromEvent(Event);
				if (Gained > 0)
				{
					const int32 NewProgress = FMath::Min(Quests[QuestIndex].Progress[i] + Gained, Required);
					Quests[QuestIndex].Progress[i] = NewProgress;
					bProgressed = true;

					UE_LOG(LogQuests, Log, TEXT("%s objective %d: %d/%d"),
						*QuestTag.ToString(), i, NewProgress, Required);
					OnObjectiveProgressed.Broadcast(QuestTag, i, NewProgress, Required);
				}
			}

			if (Quests[QuestIndex].Progress[i] < Required)
			{
				bAllDone = false;
			}
		}

		if (bProgressed && bAllDone)
		{
			FinishedQuests.Add(QuestIndex);
		}
	}

	for (const int32 QuestIndex : FinishedQuests)
	{
		CompleteQuest(QuestIndex);
	}
}

void UQuestSubsystem::CompleteQuest(int32 QuestIndex)
{
	if (!Quests.IsValidIndex(QuestIndex) || Quests[QuestIndex].bCompleted)
	{
		return;
	}

	Quests[QuestIndex].bCompleted = true;

	const UQuestDefinition* Definition = Quests[QuestIndex].Definition;
	if (!Definition)
	{
		return;
	}

	UE_LOG(LogQuests, Log, TEXT("Quest completed: %s"), *Definition->QuestTag.ToString());
	GiveRewards(Definition);
	OnQuestCompleted.Broadcast(Definition->QuestTag);
}

void UQuestSubsystem::GiveRewards(const UQuestDefinition* Quest)
{
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	UInventoryComponent* Inventory = Pawn ? Pawn->FindComponentByClass<UInventoryComponent>() : nullptr;
	if (!Inventory)
	{
		UE_LOG(LogQuests, Warning, TEXT("No inventory found, rewards for %s were not given"),
			*Quest->QuestTag.ToString());
		return;
	}

	for (const FQuestReward& Reward : Quest->Rewards)
	{
		const int32 Added = Inventory->AddItemByTag(Reward.ItemTag, Reward.Count);
		if (Added < Reward.Count)
		{
			UE_LOG(LogQuests, Warning, TEXT("Only %d of %d x %s fit in the inventory"),
				Added, Reward.Count, *Reward.ItemTag.ToString());
		}
	}
}

int32 UQuestSubsystem::FindQuestIndex(FGameplayTag QuestTag) const
{
	for (int32 i = 0; i < Quests.Num(); ++i)
	{
		if (Quests[i].Definition && Quests[i].Definition->QuestTag == QuestTag)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

bool UQuestSubsystem::IsQuestActive(FGameplayTag QuestTag) const
{
	const int32 Index = FindQuestIndex(QuestTag);
	return Index != INDEX_NONE && !Quests[Index].bCompleted;
}

bool UQuestSubsystem::IsQuestCompleted(FGameplayTag QuestTag) const
{
	const int32 Index = FindQuestIndex(QuestTag);
	return Index != INDEX_NONE && Quests[Index].bCompleted;
}

int32 UQuestSubsystem::GetObjectiveProgress(FGameplayTag QuestTag, int32 ObjectiveIndex) const
{
	const int32 Index = FindQuestIndex(QuestTag);
	if (Index == INDEX_NONE || !Quests[Index].Progress.IsValidIndex(ObjectiveIndex))
	{
		return -1;
	}
	return Quests[Index].Progress[ObjectiveIndex];
}

void UQuestSubsystem::SubscribeToObjectiveChannels(const UQuestDefinition* Quest)
{
	UGameInstance* GameInstance = GetGameInstance();
	UGameEventSubsystem* Events = GameInstance ? GameInstance->GetSubsystem<UGameEventSubsystem>() : nullptr;
	if (!Events || !Quest)
	{
		return;
	}

	for (const UQuestObjective* Objective : Quest->Objectives)
	{
		if (!Objective)
		{
			continue;
		}
		const FGameplayTag Channel = Objective->GetEventChannel();
		if (Channel.IsValid() && !Subscriptions.Contains(Channel))
		{
			Subscriptions.Add(Channel, Events->Subscribe(Channel,
				FOnGameEvent::FDelegate::CreateUObject(this, &UQuestSubsystem::OnGameEvent)));
		}
	}
}

TArray<FSavedQuest> UQuestSubsystem::GetSaveData() const
{
	TArray<FSavedQuest> Result;
	for (const FActiveQuest& Quest : Quests)
	{
		if (!Quest.Definition)
		{
			continue;
		}
		FSavedQuest Saved;
		Saved.QuestTag = Quest.Definition->QuestTag;
		Saved.Progress = Quest.Progress;
		Saved.bCompleted = Quest.bCompleted;
		Result.Add(Saved);
	}
	return Result;
}

void UQuestSubsystem::RestoreFromSaveData(const TArray<FSavedQuest>& Data)
{
	Quests.Empty();

	const UQuestRegistrySubSystem* Registry = UQuestRegistrySubSystem::Get(this);
	if (!Registry)
	{
		OnQuestsRestored.Broadcast();
		return;
	}

	for (const FSavedQuest& Saved : Data)
	{
		UQuestDefinition* Definition = Registry->FindQuest(Saved.QuestTag);
		if (!Definition)
		{
			UE_LOG(LogQuests, Warning, TEXT("RestoreFromSaveData: no quest for tag %s, skipping"),
				*Saved.QuestTag.ToString());
			continue;
		}

		FActiveQuest Quest;
		Quest.Definition = Definition;
		Quest.bCompleted = Saved.bCompleted;
		Quest.Progress = Saved.Progress;

		Quest.Progress.SetNumZeroed(Definition->Objectives.Num());
		Quests.Add(Quest);

		if (!Quest.bCompleted)
		{
			SubscribeToObjectiveChannels(Definition);
		}
	}
	OnQuestsRestored.Broadcast();
}