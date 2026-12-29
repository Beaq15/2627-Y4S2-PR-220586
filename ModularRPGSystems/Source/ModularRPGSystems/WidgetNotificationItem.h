// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WidgetNotificationItem.generated.h"

class UTextBlock;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetNotificationItem : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetMessage(const FText& Message, float Lifetime);

protected:
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

private:
	void Expire();

	FTimerHandle ExpireHandle;
};
