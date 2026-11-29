// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectiveCollectItem.h"
#include "GameEventSubsystem.h"

FGameplayTag UObjectiveCollectItem::GetEventChannel() const
{
	return RPGEventTags::ItemAdded();
}

int32 UObjectiveCollectItem::GetProgressFromEvent(const FGameEvent& Event) const
{
	return Event.Subject.MatchesTag(ItemTag) ? Event.Amount : 0;
}
