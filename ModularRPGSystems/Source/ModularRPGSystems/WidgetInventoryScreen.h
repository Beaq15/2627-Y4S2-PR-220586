// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetMenuScreenBase.h"
#include "InventoryComponent.h"
#include "WidgetInventoryScreen.generated.h"

class UUniformGridPanel;
class UWidgetInventorySlot;
class UTextBlock;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetInventoryScreen : public UWidgetMenuScreenBase
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual void NativeOnDeactivated() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> SlotGrid;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UWidgetInventorySlot> SlotWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory", meta = (ClampMin = "1"))
	int32 Columns = 7;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailsText;

	UPROPERTY(meta = (BindWidgetOptional)) 
	TObjectPtr<UWidgetInventorySlot> HeldSlot;

private:
	void Rebuild();
	void ShowDetails(const FInventoryEntry& Entry);

	void HandleSlotFocused(const FInventoryEntry& Entry, UWidgetInventorySlot* FocusedSlot);

	TWeakObjectPtr<UWidgetInventorySlot> SelectedSlot;

	void HandleSlotClicked(UWidgetInventorySlot* ClickedSlot);

	UFUNCTION()
	void HandleHeldChanged();

	void RefreshAfterChange();

	int32 SelectedIndex = 0;
};
