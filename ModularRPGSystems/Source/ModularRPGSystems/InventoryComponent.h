// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "InventoryComponent.generated.h"

class UItemDefinition;

USTRUCT(BlueprintType)
struct FInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UItemDefinition> Definition = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Count = 0;
};

USTRUCT(BlueprintType)
struct FSavedInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTag ItemTag;

	UPROPERTY()
	int32 Count = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInventoryItemChanged, FGameplayTag, ItemTag, int32, Amount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryRestored);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHeldChanged);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MODULARRPGSYSTEMS_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 AddItem(UItemDefinition* Definition, int32 Count = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 AddItemByTag(FGameplayTag ItemTag, int32 Count = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 RemoveItem(FGameplayTag ItemTag, int32 Count = 1);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetItemCount(FGameplayTag ItemTag) const;

	const TArray<FInventoryEntry>& GetEntries() const { return Entries; }

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryItemChanged OnItemAdded;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryItemChanged OnItemRemoved;

	UPROPERTY(BlueprintAssignable)
	FOnInventoryRestored OnInventoryRestored;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnHeldChanged OnHeldChanged;

	const FInventoryEntry& GetHeldEntry() const { return HeldEntry; }
	bool HasHeldItem() const { return HeldEntry.Definition != nullptr && HeldEntry.Count > 0; }
	int32 GetMaxSlots() const { return MaxSlots; }

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool EquipFromEntryIndex(int32 Index);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool UnequipHeld();

	FSavedInventoryEntry GetHeldSaveData() const;
	void RestoreHeldFromSaveData(const FSavedInventoryEntry& Saved);

	TArray<FSavedInventoryEntry> GetSaveData() const;

	void RestoreFromSaveData(const TArray<FSavedInventoryEntry>& Data);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory", meta = (ClampMin = "1"))
	int32 MaxSlots = 35;

private:
	UPROPERTY(VisibleAnywhere)
	TArray<FInventoryEntry> Entries;
		
	UPROPERTY(VisibleAnywhere)
	FInventoryEntry HeldEntry;

	bool CanStore(const UItemDefinition* Definition) const;
	void StoreSilently(UItemDefinition* Definition, int32 Count);
};
