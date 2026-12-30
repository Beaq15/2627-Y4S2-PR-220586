// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetInventoryScreen.h"
#include "WidgetInventorySlot.h"
#include "InventoryComponent.h"
#include "Components/UniformGridPanel.h"
#include "GameFramework/Pawn.h"
#include "Input/UIActionBindingHandle.h"
#include "Components/TextBlock.h"
#include "ItemDefinition.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UWidgetInventoryScreen::NativeOnActivated()
{
	Super::NativeOnActivated();

	SelectedIndex = 0;

	if (APawn* Pawn = GetOwningPlayerPawn())
	{
		if (UInventoryComponent* Inventory = Pawn->FindComponentByClass<UInventoryComponent>())
		{
			Inventory->OnHeldChanged.AddUniqueDynamic(this, &UWidgetInventoryScreen::HandleHeldChanged);
		}
	}

	Rebuild();
}

void UWidgetInventoryScreen::NativeOnDeactivated()
{
	if (APawn* Pawn = GetOwningPlayerPawn())
	{
		if (UInventoryComponent* Inventory = Pawn->FindComponentByClass<UInventoryComponent>())
		{
			Inventory->OnHeldChanged.RemoveDynamic(this, &UWidgetInventoryScreen::HandleHeldChanged);
		}
	}
	Super::NativeOnDeactivated();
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
		if (HeldSlot) { HeldSlot->SetEmpty(); }
		ShowDetails(FInventoryEntry());
		return;
	}

	const TArray<FInventoryEntry> Entries = Inventory->GetEntries();

	const int32 SafeColumns = FMath::Max(Columns, 1);
	const int32 Total = FMath::Max(Inventory->GetMaxSlots(), Entries.Num());
	const int32 Cells = FMath::DivideAndRoundUp(Total, SafeColumns) * SafeColumns;

	TArray<UWidgetInventorySlot*> Created;
	for (int32 i = 0; i < Cells; ++i)
	{
		UWidgetInventorySlot* SlotWidget = CreateWidget<UWidgetInventorySlot>(this, SlotWidgetClass);
		if (!SlotWidget) continue;

		SlotWidget->SetSlotIndex(i);
		if (Entries.IsValidIndex(i)) { SlotWidget->SetEntry(Entries[i]); }
		else { SlotWidget->SetEmpty(); }

		SlotWidget->OnSlotFocused.BindUObject(this, &UWidgetInventoryScreen::HandleSlotFocused, SlotWidget);
		SlotWidget->OnSlotClicked.BindUObject(this, &UWidgetInventoryScreen::HandleSlotClicked);
		SlotGrid->AddChildToUniformGrid(SlotWidget, i / SafeColumns, i % SafeColumns);
		Created.Add(SlotWidget);
	}

	if (HeldSlot)
	{
		HeldSlot->SetSlotIndex(INDEX_NONE);
		HeldSlot->SetIsSelected(false, false);
		if (Inventory->HasHeldItem()) { HeldSlot->SetEntry(Inventory->GetHeldEntry()); }
		else { HeldSlot->SetEmpty(); }
		HeldSlot->OnSlotFocused.BindUObject(this, &UWidgetInventoryScreen::HandleSlotFocused, HeldSlot.Get());
		HeldSlot->OnSlotClicked.BindUObject(this, &UWidgetInventoryScreen::HandleSlotClicked);
	}

	UWidgetInventorySlot* ToSelect = nullptr;
	if (SelectedIndex == INDEX_NONE && HeldSlot) { ToSelect = HeldSlot; }
	else if (Created.IsValidIndex(SelectedIndex)) { ToSelect = Created[SelectedIndex]; }
	else if (Created.Num() > 0) { ToSelect = Created[0]; }

	if (ToSelect) { HandleSlotFocused(ToSelect->GetEntry(), ToSelect); }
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
		if (Previous != FocusedSlot) { Previous->SetIsSelected(false, false); }
	}
	SelectedSlot = FocusedSlot;
	SelectedIndex = FocusedSlot ? FocusedSlot->GetSlotIndex() : 0;
	if (FocusedSlot) { FocusedSlot->SetIsSelected(true, false); }
	ShowDetails(Entry);
}

void UWidgetInventoryScreen::HandleSlotClicked(UWidgetInventorySlot* ClickedSlot)
{
	APawn* Pawn = GetOwningPlayerPawn();
	UInventoryComponent* Inventory = Pawn ? Pawn->FindComponentByClass<UInventoryComponent>() : nullptr;
	if (!Inventory || !ClickedSlot) return;

	if (ClickedSlot == HeldSlot)
	{
		Inventory->UnequipHeld();
	}
	else if (ClickedSlot->GetEntry().Definition)
	{
		Inventory->EquipFromEntryIndex(ClickedSlot->GetSlotIndex());
	}
}

void UWidgetInventoryScreen::HandleHeldChanged()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimerForNextTick(this, &UWidgetInventoryScreen::RefreshAfterChange);
	}
}

void UWidgetInventoryScreen::RefreshAfterChange()
{
	if (!IsActivated()) return;

	Rebuild();
	if (UWidgetInventorySlot* Selected = SelectedSlot.Get())
	{
		Selected->SetFocus();
	}
}