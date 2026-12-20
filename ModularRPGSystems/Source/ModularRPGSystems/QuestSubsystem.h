// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "QuestDefinition.h"
#include "QuestSubsystem.generated.h"

struct FGameEvent;

USTRUCT()
struct FActiveQuest
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UQuestDefinition> Definition = nullptr;

	UPROPERTY()
	TArray<int32> Progress;

	UPROPERTY()
	bool bCompleted = false;
};

USTRUCT()
struct FSavedQuest
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTag QuestTag;

	UPROPERTY()
	TArray<int32> Progress;

	UPROPERTY()
	bool bCompleted = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestStarted, FGameplayTag, QuestTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnObjectiveProgressed, FGameplayTag, QuestTag, int32, ObjectiveIndex, int32, Progress, int32, Required);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, FGameplayTag, QuestTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnQuestsRestored);

UCLASS()
class MODULARRPGSYSTEMS_API UQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Quests")
	bool StartQuest(UQuestDefinition* Quest);

	UFUNCTION(BlueprintPure, Category = "Quests")
	bool IsQuestActive(FGameplayTag QuestTag) const;

	UFUNCTION(BlueprintPure, Category = "Quests")
	bool IsQuestCompleted(FGameplayTag QuestTag) const;

	UFUNCTION(BlueprintPure, Category = "Quests")
	int32 GetObjectiveProgress(FGameplayTag QuestTag, int32 ObjectiveIndex) const;

	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestStarted OnQuestStarted;

	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnObjectiveProgressed OnObjectiveProgressed;

	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestCompleted OnQuestCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestsRestored OnQuestsRestored;


	TArray<FSavedQuest> GetSaveData() const;

	void RestoreFromSaveData(const TArray<FSavedQuest>& Data);
	const TArray<FActiveQuest>& GetActiveQuests() const { return Quests; }

private:
	void OnGameEvent(const FGameEvent& Event);
	void CompleteQuest(int32 QuestIndex);
	void GiveRewards(const UQuestDefinition* Quest);
	int32 FindQuestIndex(FGameplayTag QuestTag) const;

	void SubscribeToObjectiveChannels(const UQuestDefinition* Quest);

	UPROPERTY()
	TArray<FActiveQuest> Quests;

	TMap<FGameplayTag, FDelegateHandle> Subscriptions;
};
