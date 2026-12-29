// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "InventoryComponent.h"
#include "WidgetInventorySlot.generated.h"

class UImage;
class UTextBlock;

DECLARE_DELEGATE_OneParam(FOnInventorySlotFocused, const FInventoryEntry&);

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetInventorySlot : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	void SetEntry(const FInventoryEntry& Entry);
	void SetEmpty();

	FOnInventorySlotFocused OnSlotFocused;

protected:

	virtual void NativeOnHovered() override;
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountText;

private:
	FInventoryEntry CurrentEntry;
};
