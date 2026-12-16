// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SaveSubsystem.generated.h"

class URPGSaveGame;
class UInventoryComponent;

UCLASS()
class MODULARRPGSYSTEMS_API USaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveGame(const FString& SlotName = TEXT("Slot1"));

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadGame(const FString& SlotName = TEXT("Slot1"));

	UFUNCTION(BlueprintPure, Category = "Save")
	bool DoesSaveExist(const FString& SlotName = TEXT("Slot1")) const;

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool DeleteSave(const FString& SlotName = TEXT("Slot1"));

	URPGSaveGame* CaptureState(UInventoryComponent* Inventory) const;
	bool ApplyState(const URPGSaveGame* Save, UInventoryComponent* Inventory);

private:
	UInventoryComponent* FindPlayerInventory() const;

	static constexpr int32 UserIndex = 0;
};

