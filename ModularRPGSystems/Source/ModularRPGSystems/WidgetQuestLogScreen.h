// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetMenuScreenBase.h"
#include "GameplayTagContainer.h"
#include "WidgetQuestLogScreen.generated.h"

class UVerticalBox;
class UTextBlock;
class UWidgetQuestEntry;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetQuestLogScreen : public UWidgetMenuScreenBase
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> QuestList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailsText;

	UPROPERTY(EditDefaultsOnly, Category = "Quest Log")
	TSubclassOf<UWidgetQuestEntry> EntryClass;

	UPROPERTY(EditDefaultsOnly, Category = "Quest Log", meta = (ClampMin = "0"))
	float EntrySpacing = 8.f;

private:
	void Rebuild();
	void ShowDetails(const FGameplayTag& QuestTag);

	void HandleEntryFocused(const FGameplayTag& QuestTag, UWidgetQuestEntry* FocusedEntry);

	TWeakObjectPtr<UWidgetQuestEntry> SelectedEntry;
};
