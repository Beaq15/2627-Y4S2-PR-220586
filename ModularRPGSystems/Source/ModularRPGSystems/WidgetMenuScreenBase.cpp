// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetMenuScreenBase.h"
#include "Input/CommonUIInputTypes.h"

void UWidgetMenuScreenBase::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (!CloseActionRow.IsNull())
	{
		FBindUIActionArgs Args(CloseActionRow,
			FSimpleDelegate::CreateUObject(this, &UWidgetMenuScreenBase::HandleClose));
		Args.bDisplayInActionBar = false;
		CloseBinding = RegisterUIActionBinding(Args);
	}
}

void UWidgetMenuScreenBase::NativeOnDeactivated()
{
	CloseBinding.Unregister();
	Super::NativeOnDeactivated();
}

void UWidgetMenuScreenBase::HandleClose()
{
	DeactivateWidget();
}