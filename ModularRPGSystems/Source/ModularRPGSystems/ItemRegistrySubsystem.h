// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "ItemRegistrySubsystem.generated.h"

class UItemDefinition;

UCLASS()
class MODULARRPGSYSTEMS_API UItemRegistrySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	UFUNCTION(BlueprintPure, Category = "Items")
	UItemDefinition* FindItem(FGameplayTag ItemTag) const;

	static UItemRegistrySubsystem* Get(const UObject* WorldContextObject);

private:
	UPROPERTY()
	TMap<FGameplayTag, TObjectPtr<UItemDefinition>> Items;
};
