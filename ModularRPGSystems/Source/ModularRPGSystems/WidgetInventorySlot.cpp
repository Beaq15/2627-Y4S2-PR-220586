// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetInventorySlot.h"
#include "InventoryComponent.h"
#include "ItemDefinition.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWidgetInventorySlot::SetEntry(const FInventoryEntry& Entry)
{
	CurrentEntry = Entry;

	if (!Entry.Definition)
	{
		SetEmpty();
		return;
	}

	if (IconImage)
	{
		if (UTexture2D* Icon = Entry.Definition->Icon.LoadSynchronous())
		{
			IconImage->SetBrushFromTexture(Icon);
			IconImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			IconImage->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	if (CountText)
	{
		CountText->SetText(FText::AsNumber(Entry.Count));
		CountText->SetVisibility(Entry.Count > 1 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

void UWidgetInventorySlot::SetEmpty()
{
	CurrentEntry = FInventoryEntry();
	if (IconImage) { IconImage->SetVisibility(ESlateVisibility::Hidden); }
	if (CountText) { CountText->SetVisibility(ESlateVisibility::Collapsed); }
}

void UWidgetInventorySlot::NativeOnHovered()
{
	Super::NativeOnHovered();
	OnSlotFocused.ExecuteIfBound(CurrentEntry);
}

void UWidgetInventorySlot::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	OnSlotFocused.ExecuteIfBound(CurrentEntry);
}

void UWidgetInventorySlot::NativeOnClicked()
{
	Super::NativeOnClicked();
	OnSlotClicked.ExecuteIfBound(this);
}