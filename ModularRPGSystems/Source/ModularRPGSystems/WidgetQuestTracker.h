// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"
#include "WidgetQuestTracker.generated.h"

class UTextBlock;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetQuestTracker : public UCommonUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> QuestText;

private:
	void Refresh();

	UFUNCTION()
	void HandleQuestStarted(FGameplayTag QuestTag);

	UFUNCTION()
	void HandleObjectiveProgressed(FGameplayTag QuestTag, int32 ObjectiveIndex, int32 Progress, int32 Required);

	UFUNCTION()
	void HandleQuestCompleted(FGameplayTag QuestTag);

	UFUNCTION()
	void HandleQuestsRestored();
};
