// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetNotificationItem.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UWidgetNotificationItem::SetMessage(const FText& Message, float Lifetime)
{
	if (MessageText)
	{
		MessageText->SetText(Message);
	}
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(ExpireHandle, this, &UWidgetNotificationItem::Expire, Lifetime, false);
	}
}

void UWidgetNotificationItem::Expire()
{
	RemoveFromParent();
}

void UWidgetNotificationItem::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ExpireHandle);
	}
	Super::NativeDestruct();
}