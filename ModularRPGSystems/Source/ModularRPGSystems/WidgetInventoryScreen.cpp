// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetInventoryScreen.h"
#include "WidgetInventorySlot.h"
#include "InventoryComponent.h"
#include "Components/UniformGridPanel.h"
#include "GameFramework/Pawn.h"
#include "Input/UIActionBindingHandle.h"
#include "Components/TextBlock.h"
#include "ItemDefinition.h"

void UWidgetInventoryScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	Rebuild();
}

void UWidgetInventoryScreen::Rebuild()
{
	if (!SlotGrid || !SlotWidgetClass) return;
	SlotGrid->ClearChildren();
	SelectedSlot = nullptr;

	const APawn* Pawn = GetOwningPlayerPawn();
	const UInventoryComponent* Inventory = Pawn ? Pawn->FindComponentByClass<UInventoryComponent>() : nullptr;
	if (!Inventory)
	{
		ShowDetails(FInventoryEntry());
		return;
	}

	FInventoryEntry FirstEntry;
	bool bHasFirst = false;
	int32 Index = 0;
	UWidgetInventorySlot* FirstSlot = nullptr;
	for (const FInventoryEntry& Entry : Inventory->GetEntries())
	{
		UWidgetInventorySlot* SlotWidget = CreateWidget<UWidgetInventorySlot>(this, SlotWidgetClass);
		if (!bHasFirst)
		{
			FirstEntry = Entry;
			FirstSlot = SlotWidget;
			bHasFirst = true;
		}

		SlotWidget->SetEntry(Entry);
		SlotWidget->OnSlotFocused.BindUObject(this, &UWidgetInventoryScreen::HandleSlotFocused, SlotWidget);
		SlotGrid->AddChildToUniformGrid(SlotWidget, Index / Columns, Index % Columns);
		++Index;
	}

	if (bHasFirst) { HandleSlotFocused(FirstEntry, FirstSlot); }
	else { ShowDetails(FInventoryEntry()); }
}

UWidget* UWidgetInventoryScreen::NativeGetDesiredFocusTarget() const
{
	return SlotGrid ? SlotGrid->GetChildAt(0) : nullptr;
}

TOptional<FUIInputConfig> UWidgetInventoryScreen::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UWidgetInventoryScreen::ShowDetails(const FInventoryEntry& Entry)
{
	if (!DetailsText) return;

	if (!Entry.Definition)
	{
		DetailsText->SetText(FText::FromString(TEXT("Inventory is empty.")));
		return;
	}

	const UItemDefinition* Def = Entry.Definition;
	const FText Name = Def->DisplayName.IsEmpty()
		? FText::FromName(Def->ItemTag.GetTagName())
		: Def->DisplayName;

	FString Text = Name.ToString();
	if (Entry.Count > 1)
	{
		Text += FString::Printf(TEXT("  x%d"), Entry.Count);
	}
	if (!Def->Description.IsEmpty())
	{
		Text += TEXT("\n\n") + Def->Description.ToString();
	}
	DetailsText->SetText(FText::FromString(Text));
}

void UWidgetInventoryScreen::HandleSlotFocused(const FInventoryEntry& Entry, UWidgetInventorySlot* FocusedSlot)
{
	if (UWidgetInventorySlot* Previous = SelectedSlot.Get())
	{
		if (Previous != FocusedSlot)
		{
			Previous->SetIsSelected(false, false);
		}
	}
	SelectedSlot = FocusedSlot;
	if (FocusedSlot)
	{
		FocusedSlot->SetIsSelected(true, false);
	}
	ShowDetails(Entry);
}