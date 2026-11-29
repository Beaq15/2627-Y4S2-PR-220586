// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemRegistrySubsystem.h"
#include "ItemDefinition.h"
#include "Engine/AssetManager.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogItemRegistry, Log, All);

void UItemRegistrySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UAssetManager& AssetManager = UAssetManager::Get();

	TArray<FPrimaryAssetId> Ids;
	AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("Item")), Ids);

	for (const FPrimaryAssetId& Id : Ids)
	{
		UItemDefinition* Definition = Cast<UItemDefinition>(AssetManager.GetPrimaryAssetPath(Id).TryLoad());
		if (!Definition)
		{
			UE_LOG(LogItemRegistry, Warning, TEXT("Could not load item asset %s"), *Id.ToString());
			continue;
		}
		if (!Definition->ItemTag.IsValid())
		{
			UE_LOG(LogItemRegistry, Warning, TEXT("%s has no ItemTag, skipping"), *Id.ToString());
			continue;
		}
		if (Items.Contains(Definition->ItemTag))
		{
			UE_LOG(LogItemRegistry, Warning, TEXT("Duplicate ItemTag %s on %s, skipping"),
				*Definition->ItemTag.ToString(), *Id.ToString());
			continue;
		}
		Items.Add(Definition->ItemTag, Definition);
	}

	UE_LOG(LogItemRegistry, Log, TEXT("Item registry loaded %d items"), Items.Num());
}

UItemDefinition* UItemRegistrySubsystem::FindItem(FGameplayTag ItemTag) const
{
	const TObjectPtr<UItemDefinition>* Found = Items.Find(ItemTag);
	return Found ? Found->Get() : nullptr;
}

UItemRegistrySubsystem* UItemRegistrySubsystem::Get(const UObject* WorldContextObject)
{
	const UWorld* World = GEngine
		? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull)
		: nullptr;
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UItemRegistrySubsystem>() : nullptr;
}