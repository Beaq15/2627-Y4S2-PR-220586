// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayTagContainer.h"
#include "QuestObjective.generated.h"

struct FGameEvent;

UCLASS(Abstract, EditInlineNew, DefaultToInstanced)
class MODULARRPGSYSTEMS_API UQuestObjective : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Objective")
	FText Description;

	virtual FGameplayTag GetEventChannel() const { return FGameplayTag(); }

	virtual int32 GetRequiredAmount() const { return 1; }

	virtual int32 GetProgressFromEvent(const FGameEvent& Event) const { return 0; }
};
