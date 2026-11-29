// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "GameEventSubsystem.generated.h"

namespace RPGEventTags
{
	inline FGameplayTag ItemAdded() { return FGameplayTag::RequestGameplayTag(TEXT("Event.Item.Added")); }
	inline FGameplayTag ItemRemoved() { return FGameplayTag::RequestGameplayTag(TEXT("Event.Item.Removed")); }
}

USTRUCT(BlueprintType)
struct FGameEvent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag Channel;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag Subject;

	UPROPERTY(BlueprintReadWrite)
	int32 Amount = 1;

	FGameEvent() = default;
	FGameEvent(FGameplayTag InChannel, FGameplayTag InSubject, int32 InAmount)
		: Channel(InChannel), Subject(InSubject), Amount(InAmount) {}
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnGameEvent, const FGameEvent&);

UCLASS()
class MODULARRPGSYSTEMS_API UGameEventSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	void Broadcast(const FGameEvent& Event);
	
	FDelegateHandle Subscribe(FGameplayTag Channel, const FOnGameEvent::FDelegate& Callback);
	void Unsubscribe(FGameplayTag Channel, FDelegateHandle Handle);

	static UGameEventSubsystem* Get(const UObject* WorldContextObject);

private:
	TMap<FGameplayTag, FOnGameEvent> Listeners;
};
