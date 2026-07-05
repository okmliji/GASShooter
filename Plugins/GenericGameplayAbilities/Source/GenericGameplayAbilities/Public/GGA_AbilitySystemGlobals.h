// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"
#include "GGA_AbilitySystemStructLibrary.h"
#include "GGA_AbilitySystemGlobals.generated.h"

class IGGA_AbilitySystemGlobalsEventReceiver;


/**
 * Extended version of AbilitySystemGlobal class.
 *
 * Put following lines to your DefaultGame.ini to use this version.
 * [/Script/GameplayAbilities.AbilitySystemGlobals]
 * AbilitySystemGlobalsClassName="/Script/ParagonAssets.PAAbilitySystemGlobals"
 */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_AbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()

public:
	virtual void GlobalPreGameplayEffectSpecApply(FGameplayEffectSpec& Spec, UAbilitySystemComponent* AbilitySystemComponent) override;

	/**
	 * Get AbilitySystemGlobals object reference. 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Globals")
	static const UAbilitySystemGlobals* GetAbilitySystemGlobals();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Globals", meta=(DynamicOutputParam=ReturnValue, DeterminesOutputType=DesiredClass))
	static const UAbilitySystemGlobals* GetTypedAbilitySystemGloabls(TSubclassOf<UAbilitySystemGlobals> DesiredClass);

	UFUNCTION(BlueprintCallable, Category = "GGA|Globals", meta=(DefaultToSelf="NewReceiver"))
	static void RegisterEventReceiver(TScriptInterface<IGGA_AbilitySystemGlobalsEventReceiver> NewReceiver);

	UFUNCTION(BlueprintCallable, Category = "GGA|Globals", meta=(DefaultToSelf="NewReceiver"))
	static void UnregisterEventReceiver(TScriptInterface<IGGA_AbilitySystemGlobalsEventReceiver> NewReceiver);

	/**
	 * Get all current loaded curve tables.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Globals")
	TArray<UCurveTable*> GetAttributeDefaultsTables() const;

	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category = "GGA|Globals")
	void InitAttributeSetDefaults(UAbilitySystemComponent* AbilitySystem, const FGGA_AttributeGroupName& GroupName, int32 Level = 1, bool bInitialInit = false) const;

	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category = "GGA|Globals")
	void ApplyAttributeDefault(UAbilitySystemComponent* AbilitySystem, FGameplayAttribute& InAttribute, const FGGA_AttributeGroupName& GroupName, int32 Level) const;

private:
	UPROPERTY()
	TArray<TScriptInterface<IGGA_AbilitySystemGlobalsEventReceiver>> Receivers;
};


// This class does not need to be modified.
UINTERFACE()
class GENERICGAMEPLAYABILITIES_API UGGA_AbilitySystemGlobalsEventReceiver : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GENERICGAMEPLAYABILITIES_API IGGA_AbilitySystemGlobalsEventReceiver
{
	GENERATED_BODY()

public:
	virtual void ReceiveGlobalPreGameplayEffectSpecApply(FGameplayEffectSpec& Spec, UAbilitySystemComponent* AbilitySystemComponent);

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
protected:
	virtual void OnGlobalPreGameplayEffectSpecApply(FGameplayEffectSpec& Spec, UAbilitySystemComponent* AbilitySystemComponent) = 0;

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category="GGA|Global", meta=(DisplayName="On Global Pre Gameplay Effect Spec Apply"))
	void OnGlobalPreGameplayEffectSpecApply_Bp(const FGameplayEffectSpec& Spec, UAbilitySystemComponent* AbilitySystemComponent, FGameplayTagContainer& OutDynamicTagsAppendToSpec);
};
