// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "WidgetMenuScreenBase.generated.h"

/**
 * 
 */
UCLASS()
class MODULARRPGSYSTEMS_API UWidgetMenuScreenBase : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	FDataTableRowHandle CloseActionRow;

	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;

private:
	void HandleClose();

	FUIActionBindingHandle CloseBinding;
};
