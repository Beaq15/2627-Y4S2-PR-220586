// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "InventoryComponent.h"
#include "QuestSubsystem.h"
#include "RPGSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class MODULARRPGSYSTEMS_API URPGSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	TArray<FSavedInventoryEntry> Inventory;

	UPROPERTY()
	FSavedInventoryEntry HeldItem;

	UPROPERTY()
	TArray<FSavedQuest> Quests;
};
