// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetInventoryScreen.h"
#include "WidgetInventorySlot.h"
#include "InventoryComponent.h"
#include "Components/UniformGridPanel.h"
#include "GameFramework/Pawn.h"
#include "Input/UIActionBindingHandle.h"

void UWidgetInventoryScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	Rebuild();
}

void UWidgetInventoryScreen::Rebuild()
{
	if (!SlotGrid || !SlotWidgetClass) return;
	SlotGrid->ClearChildren();

	const APawn* Pawn = GetOwningPlayerPawn();
	const UInventoryComponent* Inventory = Pawn ? Pawn->FindComponentByClass<UInventoryComponent>() : nullptr;
	if (!Inventory) return;

	int32 Index = 0;
	for (const FInventoryEntry& Entry : Inventory->GetEntries())
	{
		UWidgetInventorySlot* SlotWidget = CreateWidget<UWidgetInventorySlot>(this, SlotWidgetClass);
		SlotWidget->SetEntry(Entry);
		SlotGrid->AddChildToUniformGrid(SlotWidget, Index / Columns, Index % Columns);
		++Index;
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