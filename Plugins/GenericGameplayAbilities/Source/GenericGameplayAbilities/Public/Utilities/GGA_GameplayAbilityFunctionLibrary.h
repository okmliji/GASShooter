// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GGA_GameplayAbilityFunctionLibrary.generated.h"

class UGameplayAbility;

/**
 * 
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayAbilityFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** Check if ability spec handle is valid. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility")
	static bool IsAbilitySpecHandleValid(FGameplayAbilitySpecHandle Handle);

	/** Get DefaultObject from Ability Class. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility")
	static const UGameplayAbility* GetAbilityCDOFromClass(TSubclassOf<UGameplayAbility> AbilityClass);

	/** Gets the current AbilitySpecHandle- can only be called on instanced abilities. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category= "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	FGameplayAbilitySpecHandle GetCurrentAbilitySpecHandle(const UGameplayAbility* Ability) const;

	/** Returns true if the ability is currently active */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category= "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static bool IsAbilityActive(const UGameplayAbility* Ability);

	/** Return how an ability replicates state/events to everyone on the network */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category= "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static EGameplayAbilityReplicationPolicy::Type GetReplicationPolicy(const UGameplayAbility* Ability);

	/** Returns how the ability is instanced when executed. This limits what an ability can do in its implementation. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category= "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static EGameplayAbilityInstancingPolicy::Type GetInstancingPolicy(const UGameplayAbility* Ability);
	
	/** This ability has these tags */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static FGameplayTagContainer GetAbilityTags(const UGameplayAbility* Ability);

	/** Is this ability running on a predicting client, this is false in single player */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static bool IsPredictingClient(const UGameplayAbility* Ability);

	/** True if this is on the server and is being executed for a non-local player, false in single player */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	static bool IsForRemoteClient(const UGameplayAbility* Ability);

	/** True if we are authority or we have a valid prediciton key that is expected to work */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayAbility", meta = (DefaultToSelf="Ability"))
	bool HasAuthorityOrPredictionKey(const UGameplayAbility* Ability);
};



