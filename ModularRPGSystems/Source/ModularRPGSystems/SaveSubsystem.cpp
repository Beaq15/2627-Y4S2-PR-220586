// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveSubsystem.h"
#include "RPGSaveGame.h"
#include "InventoryComponent.h"
#include "QuestSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY_STATIC(LogSaveSystem, Log, All);

UInventoryComponent* USaveSubsystem::FindPlayerInventory() const
{
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Pawn)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("FindPlayerInventory: there is no player pawn"));
		return nullptr;
	}

	UInventoryComponent* Inventory = Pawn->FindComponentByClass<UInventoryComponent>();
	if (!Inventory)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("FindPlayerInventory: %s has no inventory component"), *Pawn->GetName());
	}
	return Inventory;
}

URPGSaveGame* USaveSubsystem::CaptureState(UInventoryComponent* Inventory) const
{
	if (!Inventory)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("CaptureState: no inventory was given"));
		return nullptr;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UQuestSubsystem* QuestSystem = GameInstance ? GameInstance->GetSubsystem<UQuestSubsystem>() : nullptr;
	if (!QuestSystem)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("CaptureState: the quest subsystem was not found"));
		return nullptr;
	}

	URPGSaveGame* Save = Cast<URPGSaveGame>(UGameplayStatics::CreateSaveGameObject(URPGSaveGame::StaticClass()));
	if (!Save)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("CaptureState: could not create the save object"));
		return nullptr;
	}

	Save->Inventory = Inventory->GetSaveData();
	Save->HeldItem = Inventory->GetHeldSaveData();
	Save->Quests = QuestSystem->GetSaveData();
	return Save;
}

bool USaveSubsystem::ApplyState(const URPGSaveGame* Save, UInventoryComponent* Inventory)
{
	if (!Save)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("ApplyState: no save object was given"));
		return false;
	}

	if (!Inventory)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("ApplyState: no inventory was given"));
		return false;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UQuestSubsystem* QuestSystem = GameInstance ? GameInstance->GetSubsystem<UQuestSubsystem>() : nullptr;
	if (!QuestSystem)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("ApplyState: the quest subsystem was not found"));
		return false;
	}

	Inventory->RestoreFromSaveData(Save->Inventory);
	Inventory->RestoreHeldFromSaveData(Save->HeldItem);
	QuestSystem->RestoreFromSaveData(Save->Quests);

	UE_LOG(LogSaveSystem, Log, TEXT("Restored %d inventory entries and %d quests"),
		Save->Inventory.Num(), Save->Quests.Num());
	return true;
}

bool USaveSubsystem::SaveGame(const FString& SlotName)
{
	UInventoryComponent* Inventory = FindPlayerInventory();
	if (!Inventory)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("SaveGame: nothing was saved, there is no player inventory"));
		return false;
	}

	URPGSaveGame* Save = CaptureState(Inventory);
	if (!Save)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("SaveGame: nothing was saved, the game state could not be collected"));
		return false;
	}

	if (!UGameplayStatics::SaveGameToSlot(Save, SlotName, UserIndex))
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("SaveGame: writing slot '%s' failed"), *SlotName);
		return false;
	}

	UE_LOG(LogSaveSystem, Log, TEXT("Saved slot '%s': %d inventory entries, %d quests"),
		*SlotName, Save->Inventory.Num(), Save->Quests.Num());
	return true;
}

bool USaveSubsystem::LoadGame(const FString& SlotName)
{
	if (!DoesSaveExist(SlotName))
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("LoadGame: slot '%s' does not exist"), *SlotName);
		return false;
	}

	URPGSaveGame* Save = Cast<URPGSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!Save)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("LoadGame: slot '%s' could not be read as an RPG save"), *SlotName);
		return false;
	}

	UInventoryComponent* Inventory = FindPlayerInventory();
	if (!Inventory)
	{
		UE_LOG(LogSaveSystem, Warning, TEXT("LoadGame: nothing was loaded, there is no player inventory"));
		return false;
	}

	return ApplyState(Save, Inventory);
}

bool USaveSubsystem::DoesSaveExist(const FString& SlotName) const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}

bool USaveSubsystem::DeleteSave(const FString& SlotName)
{
	return UGameplayStatics::DeleteGameInSlot(SlotName, UserIndex);
}