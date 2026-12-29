// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"
#include "WidgetNotificationFeed.generated.h"

class UVerticalBox;
class UWidgetNotificationItem;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetNotificationFeed : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	void AddMessage(const FText& Message);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> MessageBox;

	UPROPERTY(EditDefaultsOnly, Category = "Notifications")
	TSubclassOf<UWidgetNotificationItem> ItemClass;

	UPROPERTY(EditDefaultsOnly, Category = "Notifications", meta = (ClampMin = "0.5"))
	float MessageLifetime = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Notifications", meta = (ClampMin = "1"))
	int32 MaxMessages = 5;

private:
	UFUNCTION()
	void HandleQuestStarted(FGameplayTag QuestTag);

	UFUNCTION()
	void HandleQuestCompleted(FGameplayTag QuestTag);

	FText GetQuestName(const FGameplayTag& QuestTag) const;

};
