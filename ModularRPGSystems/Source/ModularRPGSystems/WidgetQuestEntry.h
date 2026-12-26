// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "GameplayTagContainer.h"
#include "WidgetQuestEntry.generated.h"

class UTextBlock;
struct FActiveQuest;

DECLARE_DELEGATE_OneParam(FOnQuestEntryFocused, const FGameplayTag&);

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetQuestEntry : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	void SetQuest(const FActiveQuest& Quest);

	FOnQuestEntryFocused OnEntryFocused;

protected:
	virtual void NativeOnHovered() override;
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

private:
	FGameplayTag QuestTag;
};
