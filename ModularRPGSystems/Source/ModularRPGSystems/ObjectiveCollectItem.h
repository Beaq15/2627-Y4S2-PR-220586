// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "QuestObjective.h"
#include "ObjectiveCollectItem.generated.h"

/**
 * 
 */
UCLASS(DisplayName = "Collect Item")
class MODULARRPGSYSTEMS_API UObjectiveCollectItem : public UQuestObjective
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Objective", meta = (Categories = "Item"))
	FGameplayTag ItemTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Objective", meta = (ClampMin = "1"))
	int32 Amount = 1;

	virtual FGameplayTag GetEventChannel() const override;
	virtual int32 GetRequiredAmount() const override { return Amount; }
	virtual int32 GetProgressFromEvent(const FGameEvent& Event) const override;
};
