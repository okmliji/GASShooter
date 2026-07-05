// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.


#include "TargetTypes/GGA_TargetType_UseOwner.h"


void UGGA_TargetType_UseOwner::GetTargets_Implementation(AActor* TargetingActor, FGameplayEventData EventData, TArray<FHitResult>& OutHitResults, TArray<AActor*>& OutActors) const
{
	OutActors.Add(TargetingActor);
}
