// Fill out your copyright notice in the Description page of Project Settings.


#include "QuestRegistrySubSystem.h"
#include "QuestDefinition.h"
#include "Engine/AssetManager.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogQuestRegistry, Log, All);

void UQuestRegistrySubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UAssetManager& AssetManager = UAssetManager::Get();

	TArray<FPrimaryAssetId> Ids;
	AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("Quest")), Ids);

	for (const FPrimaryAssetId& Id : Ids)
	{
		UQuestDefinition* Definition = Cast<UQuestDefinition>(AssetManager.GetPrimaryAssetPath(Id).TryLoad());
		if (!Definition)
		{
			UE_LOG(LogQuestRegistry, Warning, TEXT("Could not load quest asset %s"), *Id.ToString());
			continue;
		}
		if (!Definition->QuestTag.IsValid())
		{
			UE_LOG(LogQuestRegistry, Warning, TEXT("%s has no QuestTag, skipping"), *Id.ToString());
			continue;
		}
		if (Quests.Contains(Definition->QuestTag))
		{
			UE_LOG(LogQuestRegistry, Warning, TEXT("Duplicate QuestTag %s on %s, skipping"),
				*Definition->QuestTag.ToString(), *Id.ToString());
			continue;
		}
		Quests.Add(Definition->QuestTag, Definition);
	}

	UE_LOG(LogQuestRegistry, Log, TEXT("Quest registry loaded %d quests"), Quests.Num());
}

UQuestDefinition* UQuestRegistrySubSystem::FindQuest(FGameplayTag QuestTag) const
{
	const TObjectPtr<UQuestDefinition>* Found = Quests.Find(QuestTag);
	return Found ? Found->Get() : nullptr;
}

UQuestRegistrySubSystem* UQuestRegistrySubSystem::Get(const UObject* WorldContextObject)
{
	const UWorld* World = GEngine
		? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull)
		: nullptr;
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UQuestRegistrySubSystem>() : nullptr;
}