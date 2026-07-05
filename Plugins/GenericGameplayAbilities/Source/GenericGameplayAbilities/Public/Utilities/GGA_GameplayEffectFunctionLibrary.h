// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GGA_GameplayEffectFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayEffectFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	
	// UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect")
	// UGameplayEffect* MakeRuntimeGameplayEffect(FString UniqueName, EGameplayEffectDurationType DurationPolicy, TArray<FGameplayModifierInfo> AttributeModifiers);

	/** Returns the magnitude of a SetByCaller modifier. Will return 0.f and Warn if the magnitude has not been set. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect")
	static float GetSetByCallerMagnitudeByTag(FGameplayEffectSpecHandle SpecHandle, FGameplayTag DataTag, bool WarnIfNotFound = false, float DefaultIfNotFound = 0.0f);

	/**
	 * Extracts the Set by Caller Magnitude from a Gameplay Effect Spec
	 *
	 * @param SpecHandle The Gameplay Effect Spec Handle to get the info from
	 * @param DataName The effect name to query
	 * 
	 * @return The magnitude value if found, zero otherwise
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect")
	static float GetSetByCallerMagnitudeByName(FGameplayEffectSpecHandle SpecHandle, FName DataName);

	/** Returns the list of gameplay tags applicable to this effect, defaults to the owner's tags */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Context")
	static void GetOwnedGameplayTags(FGameplayEffectContextHandle EffectContext, FGameplayTagContainer& ActorTagContainer, FGameplayTagContainer& SpecTagContainer);

	/** Sets the instigator and effect causer. Instigator is who owns the ability that spawned this, EffectCauser is the actor that is the physical source of the effect, such as a weapon. They can be the same. */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Context")
	static void AddInstigator(FGameplayEffectContextHandle EffectContext, AActor* InInstigator, AActor* InEffectCauser);

	/** Modify the effect causer actor, useful when that information is added after creation */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Context")
	static void SetEffectCauser(FGameplayEffectContextHandle EffectContext, AActor* InEffectCauser);

	/** Sets Ability instance and CDO parameters on context */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Context")
	static void SetAbility(FGameplayEffectContextHandle EffectContext, const UGameplayAbility* InGameplayAbility);

	/** Returns the Ability CDO */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static const UGameplayAbility* GetAbilityCDO(FGameplayEffectContextHandle EffectContext);

	/** Returns the Ability Instance (never replicated) */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static const UGameplayAbility* GetAbilityInstance(FGameplayEffectContextHandle EffectContext);

	/** Returns level this context was executed at */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static int32 GetAbilityLevel(FGameplayEffectContextHandle EffectContext);

	/** Returns the ability system component of the instigator of this effect */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static UAbilitySystemComponent* GetInstigatorAbilitySystemComponent(FGameplayEffectContextHandle EffectContext);

	/** Returns the ability system component of the instigator that started the whole chain */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static UAbilitySystemComponent* GetOriginalInstigatorAbilitySystemComponent(FGameplayEffectContextHandle EffectContext);

	/** Sets the object this effect was created from. */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Context")
	static void AddSourceObject(FGameplayEffectContextHandle EffectContext, const UObject* NewSourceObject);

	/** Returns the ability system component of the instigator that started the whole chain */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Context")
	static bool HasOrigin(FGameplayEffectContextHandle EffectContext);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect")
	static bool IsActiveGameplayEffectHandleValid(FActiveGameplayEffectHandle Handle);
};
