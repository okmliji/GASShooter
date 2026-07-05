// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GGA_AbilitySystemStructLibrary.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GGA_GameplayEffectContainerFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayEffectContainerFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Check if Container valid.
	 * 检查Container是否有效 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Container")
	static bool IsValidContainer(const FGGA_GameplayEffectContainer& Container);
	
	/** Checks if spec has any effects */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Container")
	static bool HasValidEffects(const FGGA_GameplayEffectContainerSpec& ContainerSpec);

	/** Checks if spec has any targets */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayEffect|Container")
	static bool HasValidTargets(const FGGA_GameplayEffectContainerSpec& ContainerSpec);

	/**
	 * Adds targets to a copy of the passed in effect container spec and returns it
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Container", meta = (AutoCreateRefTerm = "HitResults,TargetActors"))
	static FGGA_GameplayEffectContainerSpec AddTargets(const FGGA_GameplayEffectContainerSpec& ContainerSpec, const TArray<FHitResult>& HitResults,
	                                                   const TArray<AActor*>& TargetActors);

	/**
	 * @brief Make gameplay effect container spec to be applied later, using the passed in container and event data.
	 * EventData Instigator's AbilitySystemComponent as Source ASC.
	 * EventData OptionalObject1 will be set as context Effect Causer if it is a vlaid actor.
	 * EventData OptionalObject1 will be set as context source object if valid(Only when Source Ability is null).
	 * EventData Magnitude will be used as default GameplayEffectLevel.
	 * EventData TargetData will append to TargetData within returned Container Spec.
	 * @param Container Container to use.
	 * @param EventData Used for passing data to created gameplay effect instances, more details below.
	 * @param OverrideGameplayLevel Force gameplay effect level for each gameplay effect instance.
	 * @param SourceAbility Optional, will use this to get AbilitySystemComponent from ability's avatar. This will carry any set by callers from ability to ge instance.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Container", meta=(AutoCreateRefTerm = "EventData"))
	static FGGA_GameplayEffectContainerSpec MakeEffectContainerSpec(UPARAM(ref) const FGGA_GameplayEffectContainer& Container, const FGameplayEventData& EventData,
	                                                                int32 OverrideGameplayLevel = -1, UGameplayAbility* SourceAbility = nullptr);


	/**
	 * Applies a gameplay effect container spec that was previously created.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Ability|EffectContainer",meta=(DefaultToSelf="ExecutingAbility"))
	static TArray<FActiveGameplayEffectHandle> ApplyEffectContainerSpec(UGameplayAbility* ExecutingAbility, const FGGA_GameplayEffectContainerSpec& ContainerSpec);

	/**
	 * Applies a gameplay effect container spec that was previously created.
	 * @attention Will apply all effects to any actors within this spec's TargetData. 
	 * 应用之前已经创建好的效果容器。
	 * @注意 会应用所有效果到此容器实例中的TargetData.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|GameplayEffect|Container")
	static TArray<FActiveGameplayEffectHandle> ApplyExternalEffectContainerSpec(const FGGA_GameplayEffectContainerSpec& ContainerSpec);
};
