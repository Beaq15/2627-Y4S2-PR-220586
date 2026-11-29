// Fill out your copyright notice in the Description page of Project Settings.


#include "GameEventSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogGameEvents, Log, All);

void UGameEventSubsystem::Broadcast(const FGameEvent& Event)
{
	UE_LOG(LogGameEvents, Log, TEXT("%s: %s x%d"),
		*Event.Channel.ToString(), *Event.Subject.ToString(), Event.Amount);

	if (const FOnGameEvent* Delegate = Listeners.Find(Event.Channel))
	{
		FOnGameEvent Copy = *Delegate;
		Copy.Broadcast(Event);
	}
}

FDelegateHandle UGameEventSubsystem::Subscribe(FGameplayTag Channel, const FOnGameEvent::FDelegate& Callback)
{
	return Listeners.FindOrAdd(Channel).Add(Callback);
}

void UGameEventSubsystem::Unsubscribe(FGameplayTag Channel, FDelegateHandle Handle)
{
	if (FOnGameEvent* Delegate = Listeners.Find(Channel))
	{
		Delegate->Remove(Handle);
	}
}

UGameEventSubsystem* UGameEventSubsystem::Get(const UObject* WorldContextObject)
{
	const UWorld* World = GEngine
		? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull)
		: nullptr;
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UGameEventSubsystem>() : nullptr;
}