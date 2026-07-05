// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectExecutionCalculation.h"
#include "GGA_AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "GGA_AbilitySystemFunctionLibrary.generated.h"

/** Blueprint library for ability system. Many of these functions are useful to call from native as well */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_AbilitySystemFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
#pragma region AbilitySystem

	/** Tries to find an ability system component on the actor, will use AbilitySystemInterface or fall back to a component search */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem",
		meta=(DisplayName="Find Typed Ability System Component", DefaultToSelf="Actor", DynamicOutputParam="ASC", DeterminesOutputType="DesiredClass", ExpandBoolAsExecs="ReturnValue"))
	static bool FindAbilitySystemComponent(AActor* Actor, TSubclassOf<UAbilitySystemComponent> DesiredClass, UAbilitySystemComponent*& ASC);

	/** Tries to find an ability system component on the actor, will use AbilitySystemInterface or fall back to a component search */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem",
		meta=(DisplayName="Get Typed Ability System Component", DefaultToSelf="Actor", DynamicOutputParam="ReturnValue", DeterminesOutputType="DesiredClass"))
	static UAbilitySystemComponent* GetAbilitySystemComponent(AActor* Actor, TSubclassOf<UAbilitySystemComponent> DesiredClass);

	/**
	 *	Initialized the Abilities' ActorInfo - the structure that holds information about who we are acting on and who controls us.
	 *  @param InOwnerActor is the actor that logically owns this component.
	 *  @param InAvatarActor is what physical actor in the world we are acting on. Usually a Pawn but it could be a Tower, Building, Turret, etc, may be the same as Owner
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void InitAbilityActorInfo(UAbilitySystemComponent* AbilitySystem, AActor* InOwnerActor, AActor* InAvatarActor);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static AActor* GetOwnerActor(UAbilitySystemComponent* AbilitySystem);
	
	UFUNCTION(BlueprintCallable,BlueprintPure, Category = "GGA|AbilitySystem")
	static AActor* GetAvatarActor(UAbilitySystemComponent* AbilitySystem);

	/** Executes a gameplay event. Returns the number of successful ability activations triggered by the event */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	int32 HandleGameplayEvent(UAbilitySystemComponent* AbilitySystem, FGameplayTag EventTag, const FGameplayEventData& Payload);

	/**
	 * Attempts to activate the given abilities one by one, will check costs and requirements before doing so.
	 * @param AbilitiesToActivate 
	 * @param bAllowRemoteActivation If bAllowRemoteActivation is true, it will remotely activate local/server abilities, if false it will only try to locally activate the ability
	 * @param bFirstOnly If bFirstOnly is true, The execution will stop after any one of abilities is activated.
	 * @return true if all /or at least(when bFirstOnly is true) one it thinks it activated, but it may return false positives due to failure later in activation.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem", meta=(DisplayName="Try Activate Abilities(one by one)"))
	static bool TryActivateAbilities(UAbilitySystemComponent* AbilitySystem, TArray<FGameplayAbilitySpecHandle> AbilitiesToActivate, bool bAllowRemoteActivation = true, bool bFirstOnly = true);

	/** 
	 * Gets all Activatable Gameplay Abilities that match all tags in GameplayTagContainer AND for which
	 * DoesAbilitySatisfyTagRequirements() is true.  The latter requirement allows this function to find the correct
	 * ability without requiring advanced knowledge.  For example, if there are two "Melee" abilities, one of which
	 * requires a weapon and one of which requires being unarmed, then those abilities can use Blocking and Required
	 * tags to determine when they can fire.  Using the Satisfying Tags requirements simplifies a lot of usage cases.
	 * For example, Behavior Trees can use various decorators to test an ability fetched using this mechanism as well
	 * as the Task to execute the ability without needing to know that there even is more than one such ability.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void GetActivatableGameplayAbilitySpecsByAllMatchingTags(const UAbilitySystemComponent* AbilitySystem, const FGameplayTagContainer& Tags,
	                                                                TArray<FGameplayAbilitySpecHandle>& MatchingGameplayAbilities, bool bOnlyAbilitiesThatSatisfyTagRequirements = true);

	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category = "GGA|AbilitiesQuery", meta=(ExpandBoolAsExecs="ReturnValue"))
	bool GetFirstActivatableAbilityByAllMatchingTags(const UAbilitySystemComponent* AbilitySystem, FGameplayTagContainer& Tags, FGameplayAbilitySpecHandle& MatchingGameplayAbility,
	                                                 bool bOnlyAbilitiesThatSatisfyTagRequirements = true) const;

	/**
	 * Returns a list of currently active ability instances that match the tags(返回当前已经激活的所有与标记匹配的技能实例。)
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void GetActiveAbilityInstancesWithTags(const UAbilitySystemComponent* AbilitySystem, const FGameplayTagContainer& Tags, TArray<UGameplayAbility*>& MatchingAbilityInstances);


	/** Tries to get the ability instance which playing this animation.*/
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static UGameplayAbility* GetAnimatingAbility(UAbilitySystemComponent* AbilitySystem);

	/** Returns true if the passed in ability is the current animating ability */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static bool IsAnimatingAbility(UAbilitySystemComponent* AbilitySystem, UGameplayAbility* Ability);

	/** Tries to get the ability instance which playing this animation.*/
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem", meta=(DefaultToSelf="Actor"))
	static UGameplayAbility* GetAnimatingAbilityFromActor(AActor* Actor, UAnimSequenceBase* Animation);

	/**
	 * Tries to get the ability instance which playing this animation with desired ability class.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem",
		meta=(DefaultToSelf="Actor", DisplayName="Get Animating Ability from Actor", DeterminesOutputType=DesiredClass, DynamicOutputParam=AbilityInstance, ExpandBoolAsExecs=ReturnValue))
	static bool FindAnimatingAbilityFromActor(AActor* Actor, UAnimSequenceBase* Animation, TSubclassOf<UGameplayAbility> DesiredClass, UGameplayAbility*& AbilityInstance);

	/**
	* SendGameplayEventToActor的拓展版本、boo返回是否任意技能激活成功.
	*/
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem", Meta = (Tooltip = "This function can be used to trigger an ability on the actor in question with useful payload data."))
	static bool SendGameplayEventToActor(AActor* Actor, FGameplayTag EventTag, FGameplayEventData Payload);


	UFUNCTION(BlueprintPure, Category = "GGA|AbilitySystem")
	static void BreakAbilityEndedData(const FAbilityEndedData& AbilityEndedData, UGameplayAbility*& AbilityThatEnded, FGameplayAbilitySpecHandle& AbilitySpecHandle, bool& bReplicateEndAbility,
	                                  bool& bWasCancelled);

	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|AbilitySystem", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool FindAllAbilitiesWithTagsInOrder(const UAbilitySystemComponent* AbilitySystem, TArray<FGameplayTag> Tags, TArray<FGameplayAbilitySpecHandle>& OutAbilityHandles,
	                                            bool bExactMatch = true);

	/**
	 * Returns first ability that match the provided Gameplay Tag Query
	 * @param AbilitySystem Ability system to query from.
	 * @param Query Gameplay Tag Query to match
	 * @return Has valid ability found?
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|AbilitySystem", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool FindAbilityMatchingQuery(const UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle& OutAbilityHandle, FGameplayTagQuery Query);

	/**
	 * Returns first ability that match the provided tags
	 * @param AbilitySystem Ability system to query from.
	 * @param OutAbilityHandle This array will be filled with matching Ability Spec Handles
	 * @param Tags Gameplay Tags to match
	 * @param bExactMatch If true, tags must be matched exactly. Otherwise, ability matching any of the tags will be returned
	 * @return Has valid ability found?
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|AbilitySystem", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool FindAbilityWithTags(const UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle& OutAbilityHandle, FGameplayTagContainer Tags, bool bExactMatch = true);

	// Exposes AddLooseGameplayTag to Blueprint. This tag is *not* replicated.
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void AddLooseGameplayTag(UAbilitySystemComponent* AbilitySystem, const FGameplayTag& GameplayTag, int32 Count = 1);

	// Exposes AddLooseGameplayTags to Blueprint. These tags are *not* replicated.
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void AddLooseGameplayTags(UAbilitySystemComponent* AbilitySystem, const FGameplayTagContainer& GameplayTags, int32 Count = 1);

	// Exposes RemoveLooseGameplayTag to Blueprint. This tag is *not* replicated.
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void RemoveLooseGameplayTag(UAbilitySystemComponent* AbilitySystem, const FGameplayTag& GameplayTag, int32 Count = 1);

	// Exposes RemoveLooseGameplayTags to Blueprint. These tags are *not* replicated.
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void RemoveLooseGameplayTags(UAbilitySystemComponent* AbilitySystem, const FGameplayTagContainer& GameplayTags, int32 Count = 1);

	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void RemoveAllGameplayCues(UAbilitySystemComponent* AbilitySystem);

#pragma endregion

#pragma region Ability

	/**
	 * If ability is not active, try active it.If it's activated, will call input pressed. 
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void SetAbilityInputPressed(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	/**
	 * If ability is active, will call input released. 
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void SetAbilityInputReleased(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category = "GGA|AbilitySystem", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool CanActivateAbility(const UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle AbilityToActivate, FGameplayTagContainer& RelevantTags);

	// Select first ability which can be activated.
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem", meta=(ExpandBoolAsExecs="ReturnValue"))
	static bool SelectFirstCanActivateAbility(const UAbilitySystemComponent* AbilitySystem, TArray<FGameplayAbilitySpecHandle> Abilities, FGameplayAbilitySpecHandle& OutAbilityHandle);

	/** Cancels the ability of the specified type.  */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void CancelAbility(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySystem")
	static void CancelAbilities(UAbilitySystemComponent* AbilitySystem, FGameplayTagContainer WithTags, FGameplayTagContainer WithoutTags);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static bool IsAbilityInstanceActive(const UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static TArray<UGameplayAbility*> GetAbilityInstances(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static const UGameplayAbility* GetAbilityCDO(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	/** Level of Ability */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static int32 GetAbilityLevel(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	/** Get ability InputID, if bound */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static int32 GetAbilityInputId(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static UObject* GetAbilitySourceObject(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static FGameplayTagContainer GetAbilityDynamicTags(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static UGameplayAbility* GetAbilityPrimaryInstance(UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

	/** Returns true if this ability is active in any way */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|AbilitySystem")
	static bool IsAbilityActive(const UAbilitySystemComponent* AbilitySystem, FGameplayAbilitySpecHandle Ability);

#pragma endregion Ability

#pragma region AttributeSet
	/**
	 * Find existing attribute set by class.
	 */
	UFUNCTION(BlueprintCallable,BlueprintPure, Category = "GGA|AbilitySystem")
	static UAttributeSet* GetAttributeSetByClass(const UAbilitySystemComponent* AbilitySystem, const TSubclassOf<UAttributeSet> AttributeSetClass);
#pragma endregion 

#pragma region ScalableFloat
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Extensions|ScalableFloat")
	static float GetValueAtLevel(const FScalableFloat& ScalableFloat, float Level, FString ContextString);
#pragma endregion
};
