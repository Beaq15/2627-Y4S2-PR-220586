// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "QuestRegistrySubSystem.generated.h"

class UQuestDefinition;

UCLASS()
class MODULARRPGSYSTEMS_API UQuestRegistrySubSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "Quests")
	UQuestDefinition* FindQuest(FGameplayTag QuestTag) const;

	static UQuestRegistrySubSystem* Get(const UObject* WorldContextObject);

private:
	UPROPERTY()
	TMap<FGameplayTag, TObjectPtr<UQuestDefinition>> Quests;
};
