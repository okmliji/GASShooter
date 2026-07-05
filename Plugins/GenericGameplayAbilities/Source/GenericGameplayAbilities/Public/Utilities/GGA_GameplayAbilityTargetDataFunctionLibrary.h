// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GGA_GameplayAbilityTargetDataFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayAbilityTargetDataFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Creates hitresult array target data */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|TargetData")
	static FGameplayAbilityTargetDataHandle AbilityTargetDataFromHitResults(const TArray<FHitResult>& HitResults, bool OneTargetPerHandle);

	/** Modifies the context and adds this target data to the target data handle stored within */
	UFUNCTION(BlueprintCallable, Category = "GGA|TargetData")
	static void AddTargetDataToContext(UPARAM(ref) FGameplayAbilityTargetDataHandle TargetData, UPARAM(ref) FGameplayEffectContextHandle EffectContext);
};
