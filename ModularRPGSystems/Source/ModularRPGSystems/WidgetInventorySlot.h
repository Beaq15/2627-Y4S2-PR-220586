// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "InventoryComponent.h"
#include "WidgetInventorySlot.generated.h"

class UImage;
class UTextBlock;
class UWidgetInventorySlot;

DECLARE_DELEGATE_OneParam(FOnInventorySlotClicked, UWidgetInventorySlot*);
DECLARE_DELEGATE_OneParam(FOnInventorySlotFocused, const FInventoryEntry&);

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetInventorySlot : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	void SetEntry(const FInventoryEntry& Entry);
	void SetEmpty();

	FOnInventorySlotFocused OnSlotFocused;
	FOnInventorySlotClicked OnSlotClicked;

	void SetSlotIndex(int32 Index) { SlotIndex = Index; }
	int32 GetSlotIndex() const { return SlotIndex; }
	const FInventoryEntry& GetEntry() const { return CurrentEntry; }
protected:

	virtual void NativeOnHovered() override;
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativeOnClicked() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountText;

private:
	FInventoryEntry CurrentEntry;
	int32 SlotIndex = INDEX_NONE;
};
