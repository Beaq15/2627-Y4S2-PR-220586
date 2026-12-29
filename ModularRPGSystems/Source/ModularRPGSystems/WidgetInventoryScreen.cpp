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

	const TArray<FInventoryEntry> Entries = Inventory->GetEntries();

	// Never fewer cells than items, and always full rows
	const int32 SafeColumns = FMath::Max(Columns, 1);
	const int32 Total = FMath::Max(SlotCount, Entries.Num());
	const int32 Cells = FMath::DivideAndRoundUp(Total, SafeColumns) * SafeColumns;

	UWidgetInventorySlot* FirstSlot = nullptr;
	FInventoryEntry FirstEntry;

	for (int32 i = 0; i < Cells; ++i)
	{
		UWidgetInventorySlot* SlotWidget = CreateWidget<UWidgetInventorySlot>(this, SlotWidgetClass);
		if (!SlotWidget) continue;

		if (Entries.IsValidIndex(i))
		{
			SlotWidget->SetEntry(Entries[i]);
		}
		else
		{
			SlotWidget->SetEmpty();
		}

		if (!FirstSlot)
		{
			FirstSlot = SlotWidget;
			if (Entries.IsValidIndex(0))
			{
				FirstEntry = Entries[0];
			}
		}

		SlotWidget->OnSlotFocused.BindUObject(this, &UWidgetInventoryScreen::HandleSlotFocused, SlotWidget);
		SlotGrid->AddChildToUniformGrid(SlotWidget, i / SafeColumns, i % SafeColumns);
	}

	if (FirstSlot)
	{
		HandleSlotFocused(FirstEntry, FirstSlot);
	}
	else
	{
		ShowDetails(FInventoryEntry());
	}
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
		DetailsText->SetText(FText::FromString(TEXT("Empty slot")));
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