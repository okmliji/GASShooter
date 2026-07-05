// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GGA_GameplayEffectCalculationFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayEffectCalculationFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Simple accessor to owning gameplay spec */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static const FGameplayEffectSpec& GetOwningSpec(const FGameplayEffectCustomExecutionParameters& InParams);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static FGameplayEffectContextHandle GetEffectContext(const FGameplayEffectCustomExecutionParameters& InParams);

	/**
	 * Extracts the Set by Caller Magnitude from a Gameplay Effect Spec
	 * @return The magnitude value if found, zero otherwise
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|Calculation")
	static float GetSetByCallerMagnitudeByTag(const FGameplayEffectCustomExecutionParameters& InParams, const FGameplayTag& Tag, bool WarnIfNotFound = false, float DefaultIfNotFound = 0.f);

	/**
	 * Extracts the Set by Caller Magnitude from a Gameplay Effect Spec
	 * @return The magnitude value if found, zero otherwise
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|Calculation")
	static float GetSetByCallerMagnitudeByName(const FGameplayEffectCustomExecutionParameters& InParams, const FName& MagnitudeName, bool WarnIfNotFound = false, float DefaultIfNotFound = 0.f);

	/**
	 * Copies and returns the source aggregated tags from Owning Spec
	 * @return Gameplay Tag Container with the copied tags. The container will be empty if no captured source tags exist.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static FGameplayTagContainer GetSourceAggregatedTags(const FGameplayEffectCustomExecutionParameters& InParams);

	/**
	 * Copies and returns the target aggregated tags from Owning Spec
	 * @return Gameplay Tag Container with the copied tags. The container will be empty if no captured source tags exist.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static FGameplayTagContainer GetTargetAggregatedTags(const FGameplayEffectCustomExecutionParameters& InParams);

	/** Simple accessor to target ability system component */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static UAbilitySystemComponent* GetTargetASC(const FGameplayEffectCustomExecutionParameters& InParams);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static AActor* GetTargetActor(const FGameplayEffectCustomExecutionParameters& InParams);

	/** Simple accessor to source ability system component (could be null!) */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static UAbilitySystemComponent* GetSourceASC(const FGameplayEffectCustomExecutionParameters& InParams);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static AActor* GetSourceActor(const FGameplayEffectCustomExecutionParameters& InParams);

	/**
	 * Attempts to calculate the magnitude of a captured attribute given the specified parameters. Can fail if the gameplay spec doesn't have
	 * a valid capture for the attribute.
	 * @return True if the magnitude was successfully calculated, false if it was not
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static bool AttemptCalculateCapturedAttributeMagnitude(const FGameplayEffectCustomExecutionParameters& InParams, TArray<FGameplayEffectAttributeCaptureDefinition> InAttributeCaptureDefinitions,
	                                                FGameplayAttribute InAttribute,
	                                                float& OutMagnitude);

	/**
	 * Attempts to calculate the magnitude of a captured attribute given the specified parameters. Can fail if the gameplay spec doesn't have
	 * a valid capture for the attribute.
	 * @return True if the magnitude was successfully calculated, false if it was not
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static bool AttemptCalculateCapturedAttributeMagnitudeExt(const FGameplayEffectCustomExecutionParameters& InParams,const FGameplayTagContainer& SourceTags,const FGameplayTagContainer& TargetTags, TArray<FGameplayEffectAttributeCaptureDefinition> InAttributeCaptureDefinitions,
													FGameplayAttribute InAttribute,
													float& OutMagnitude);

	/**
	 * Attempts to calculate the magnitude of a captured attribute given the specified parameters, including a starting base value. 
	 * Can fail if the gameplay spec doesn't have a valid capture for the attribute.
	 * @return True if the magnitude was successfully calculated, false if it was not
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="GGA|Calculation")
	static bool AttemptCalculateCapturedAttributeMagnitudeWithBase(const FGameplayEffectCustomExecutionParameters& InParams, TArray<FGameplayEffectAttributeCaptureDefinition> InAttributeCaptureDefinitions,
	                                                        FGameplayAttribute InAttribute, float InBaseValue,float& OutMagnitude);


	/** Add the specified evaluated data to the execution's output modifiers */
	UFUNCTION(BlueprintCallable, Category="GGA|Calculation")
	static FGameplayEffectCustomExecutionOutput AddOutputModifier(UPARAM(ref) FGameplayEffectCustomExecutionOutput& InExecutionOutput, FGameplayAttribute InAttribute,
	                                                              EGameplayModOp::Type InModifierOp, float InMagnitude);


	/** Mark that the execution wants conditional gameplay effects to trigger */
	UFUNCTION(BlueprintCallable, Category="GGA|Calculation")
	void MarkConditionalGameplayEffectsToTrigger(UPARAM(ref) FGameplayEffectCustomExecutionOutput& InExecutionOutput);

	/** Mark that the execution wants conditional gameplay effects to trigger */
	UFUNCTION(BlueprintCallable, Category="GGA|Calculation")
	void MarkGameplayCuesHandledManually(UPARAM(ref) FGameplayEffectCustomExecutionOutput& InExecutionOutput);

	/** Mark that the execution has manually handled the stack count and the GE system should not attempt to automatically act upon it for emitted modifiers */
	UFUNCTION(BlueprintCallable, Category="GGA|Calculation")
	void MarkStackCountHandledManually(UPARAM(ref) FGameplayEffectCustomExecutionOutput& InExecutionOutput);

	/** Get  */
	UFUNCTION(BlueprintCallable, Category = "GGA|Calculation")
	static FGameplayEffectContextHandle GetEffectContextFromSpec(const FGameplayEffectSpec& EffectSpec);

	/** 
	* Add tag to underneath spec before applying modifers.
	* It's very usefull if you want inject aditional information via tag in your execution.
	*/
	UFUNCTION(BlueprintCallable, Category = "GGA|Calculation")
	static void AddAssetTagForPreMod(const FGameplayEffectCustomExecutionParameters& InParams, FGameplayTag NewGameplayTag);

	/** Add tags to underneath spec before applying modifers*/
	UFUNCTION(BlueprintCallable, Category = "GGA|Calculation")
	static void AddAssetTagsForPreMod(const FGameplayEffectCustomExecutionParameters& InParams, FGameplayTagContainer NewGameplayTags);

};


