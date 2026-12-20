// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "WidgetInventorySlot.generated.h"

class UImage;
class UTextBlock;
struct FInventoryEntry;

UCLASS(Abstract)
class MODULARRPGSYSTEMS_API UWidgetInventorySlot : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	void SetEntry(const FInventoryEntry& Entry);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountText;
};
