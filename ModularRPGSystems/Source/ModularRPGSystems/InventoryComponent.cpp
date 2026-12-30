// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"
#include "ItemDefinition.h"
#include "ItemRegistrySubsystem.h"
#include "GameEventSubsystem.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

int32 UInventoryComponent::AddItem(UItemDefinition* Definition, int32 Count)
{
	if (!Definition || Count <= 0) return 0;

	int32 Remaining = Count;

	// Fill existing stacks of the same item first
	for (FInventoryEntry& Entry : Entries)
	{
		if (Remaining <= 0) break;

		if (Entry.Definition && Entry.Definition->ItemTag == Definition->ItemTag)
		{
			const int32 ToAdd = FMath::Min(Definition->MaxStackSize - Entry.Count, Remaining);
			if (ToAdd > 0)
			{
				Entry.Count += ToAdd;
				Remaining -= ToAdd;
			}
		}
	}

	// Move to the next available slot
	while (Remaining > 0 && Entries.Num() < MaxSlots)
	{
		FInventoryEntry NewEntry;
		NewEntry.Definition = Definition;
		NewEntry.Count = FMath::Min(Definition->MaxStackSize, Remaining);
		Remaining -= NewEntry.Count;
		Entries.Add(NewEntry);
	}

	const int32 Added = Count - Remaining;

	if (Added > 0)
	{
		OnItemAdded.Broadcast(Definition->ItemTag, Added);
		if (UGameEventSubsystem* Events = UGameEventSubsystem::Get(this))
		{
			Events->Broadcast(FGameEvent(RPGEventTags::ItemAdded(), Definition->ItemTag, Added));
		}
	}

	return Added;
}

int32 UInventoryComponent::AddItemByTag(FGameplayTag ItemTag, int32 Count)
{
	const UItemRegistrySubsystem* Registry = UItemRegistrySubsystem::Get(this);
	UItemDefinition* Definition = Registry ? Registry->FindItem(ItemTag) : nullptr;
	if (!Definition)
	{
		UE_LOG(LogTemp, Warning, TEXT("AddItemByTag: no item registered for tag %s"), *ItemTag.ToString());
		return 0;
	}
	return AddItem(Definition, Count);
}

int32 UInventoryComponent::RemoveItem(FGameplayTag ItemTag, int32 Count)
{
	if (!ItemTag.IsValid() || Count <= 0) return 0;

	int32 Remaining = Count;

	//Remove from the last stack first
	for (int32 i = Entries.Num() - 1; i >= 0 && Remaining > 0; i--)
	{
		FInventoryEntry& Entry = Entries[i];
		if (Entry.Definition && Entry.Definition->ItemTag == ItemTag)
		{
			const int32 ToRemove = FMath::Min(Entry.Count, Remaining);
			Entry.Count -= ToRemove;
			Remaining -= ToRemove;

			if (Entry.Count <= 0)
				Entries.RemoveAt(i);
		}
	}

	const int32 Removed = Count - Remaining;

	if (Removed > 0)
	{
		OnItemRemoved.Broadcast(ItemTag, Removed);

		if (UGameEventSubsystem* Events = UGameEventSubsystem::Get(this))
		{
			Events->Broadcast(FGameEvent(RPGEventTags::ItemRemoved(), ItemTag, Removed));
		}
	}

	return Removed;
}

int32 UInventoryComponent::GetItemCount(FGameplayTag ItemTag) const
{
	int32 Total = 0;
	
	for (const FInventoryEntry& Entry : Entries)
	{
		if (Entry.Definition && Entry.Definition->ItemTag == ItemTag)
			Total += Entry.Count;
	}

	return Total;
}

TArray<FSavedInventoryEntry> UInventoryComponent::GetSaveData() const
{
	TArray<FSavedInventoryEntry> Result;
	for (const FInventoryEntry& Entry : Entries)
	{
		if (Entry.Definition && Entry.Count > 0)
		{
			FSavedInventoryEntry Saved;
			Saved.ItemTag = Entry.Definition->ItemTag;
			Saved.Count = Entry.Count;
			Result.Add(Saved);
		}
	}
	return Result;
}

void UInventoryComponent::RestoreFromSaveData(const TArray<FSavedInventoryEntry>& Data)
{
	Entries.Empty();

	const UItemRegistrySubsystem* Registry = UItemRegistrySubsystem::Get(this);
	if (!Registry)
	{
		OnInventoryRestored.Broadcast();
		return;
	}

	for (const FSavedInventoryEntry& Saved : Data)
	{
		UItemDefinition* Definition = Registry->FindItem(Saved.ItemTag);
		if (!Definition || Saved.Count <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("RestoreFromSaveData: skipping %s"), *Saved.ItemTag.ToString());
			continue;
		}
		if (Entries.Num() >= MaxSlots)
		{
			UE_LOG(LogTemp, Warning, TEXT("RestoreFromSaveData: out of slots, dropping %s"), *Saved.ItemTag.ToString());
			break;
		}

		FInventoryEntry Entry;
		Entry.Definition = Definition;
		Entry.Count = FMath::Min(Saved.Count, FMath::Max(1, Definition->MaxStackSize));
		Entries.Add(Entry);
	}

	OnInventoryRestored.Broadcast();
}

bool UInventoryComponent::CanStore(const UItemDefinition* Definition) const
{
	if (!Definition) return false;

	for (const FInventoryEntry& Entry : Entries)
	{
		if (Entry.Definition && Entry.Definition->ItemTag == Definition->ItemTag
			&& Entry.Count < Definition->MaxStackSize)
		{
			return true;
		}
	}
	return Entries.Num() < MaxSlots;
}

void UInventoryComponent::StoreSilently(UItemDefinition* Definition, int32 Count)
{
	int32 Remaining = Count;
	for (FInventoryEntry& Entry : Entries)
	{
		if (Remaining <= 0) break;
		if (Entry.Definition && Entry.Definition->ItemTag == Definition->ItemTag)
		{
			const int32 ToAdd = FMath::Min(Definition->MaxStackSize - Entry.Count, Remaining);
			if (ToAdd > 0)
			{
				Entry.Count += ToAdd;
				Remaining -= ToAdd;
			}
		}
	}
	while (Remaining > 0 && Entries.Num() < MaxSlots)
	{
		FInventoryEntry NewEntry;
		NewEntry.Definition = Definition;
		NewEntry.Count = FMath::Min(Definition->MaxStackSize, Remaining);
		Remaining -= NewEntry.Count;
		Entries.Add(NewEntry);
	}
}

bool UInventoryComponent::EquipFromEntryIndex(int32 Index)
{
	if (!Entries.IsValidIndex(Index)) return false;

	UItemDefinition* NewDefinition = Entries[Index].Definition;
	if (!NewDefinition || Entries[Index].Count <= 0) return false;

	const bool bHadHeld = HasHeldItem();
	UItemDefinition* OldDefinition = HeldEntry.Definition;
	const bool bWillFreeSlot = Entries[Index].Count == 1;

	if (bHadHeld && !bWillFreeSlot && !CanStore(OldDefinition))
	{
		UE_LOG(LogTemp, Warning, TEXT("EquipFromEntryIndex: no room to swap the held item back"));
		return false;
	}

	Entries[Index].Count -= 1;
	if (Entries[Index].Count <= 0)
	{
		Entries.RemoveAt(Index);
	}

	HeldEntry.Definition = NewDefinition;
	HeldEntry.Count = 1;

	if (bHadHeld)
	{
		if (bWillFreeSlot)
		{
			FInventoryEntry Back;
			Back.Definition = OldDefinition;
			Back.Count = 1;
			Entries.Insert(Back, Index);
		}
		else
		{
			StoreSilently(OldDefinition, 1);
		}
	}

	OnHeldChanged.Broadcast();
	return true;
}

bool UInventoryComponent::UnequipHeld()
{
	if (!HasHeldItem()) return false;
	if (!CanStore(HeldEntry.Definition))
	{
		UE_LOG(LogTemp, Warning, TEXT("UnequipHeld: the inventory is full"));
		return false;
	}

	StoreSilently(HeldEntry.Definition, HeldEntry.Count);
	HeldEntry = FInventoryEntry();
	OnHeldChanged.Broadcast();
	return true;
}

FSavedInventoryEntry UInventoryComponent::GetHeldSaveData() const
{
	FSavedInventoryEntry Saved;
	if (HasHeldItem())
	{
		Saved.ItemTag = HeldEntry.Definition->ItemTag;
		Saved.Count = HeldEntry.Count;
	}
	return Saved;
}

void UInventoryComponent::RestoreHeldFromSaveData(const FSavedInventoryEntry& Saved)
{
	HeldEntry = FInventoryEntry();

	if (Saved.ItemTag.IsValid() && Saved.Count > 0)
	{
		const UItemRegistrySubsystem* Registry = UItemRegistrySubsystem::Get(this);
		if (UItemDefinition* Definition = Registry ? Registry->FindItem(Saved.ItemTag) : nullptr)
		{
			HeldEntry.Definition = Definition;
			HeldEntry.Count = 1;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("RestoreHeldFromSaveData: skipping %s"), *Saved.ItemTag.ToString());
		}
	}

	OnHeldChanged.Broadcast();
}