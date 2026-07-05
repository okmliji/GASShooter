// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GGA_AbilitySystemEnumLibrary.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "UObject/Interface.h"
#include "GGA_GameplayAbilityInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta=(CannotImplementInterfaceInBlueprint))
class UGGA_GameplayAbilityInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * GGA Gameplay Ability Interface
 * Gameplay Ability is better integrated with GGA_AbilitySystemComponent by implementing this interface.
 * @note GGA_GameplayAbility is one of the implementors. Implement this interface only if you don't want to use GGA_GameplayAbility.
 * 实现该接口的游戏技性技能可以更好地与GGA_AbilitySystemComponent整合到一起。
 * @注意 GGA_GameplayAbility就是其中一个实现者。若你不想使用GGA_GameplayAbility你才应该自行实现该接口。
 */
class GENERICGAMEPLAYABILITIES_API IGGA_GameplayAbilityInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, Category="Ability")
	virtual EGGA_AbilityActivationGroup GetActivationGroup() const = 0;

	UFUNCTION(BlueprintCallable, Category="Ability")
	virtual void SetActivationGroup(EGGA_AbilityActivationGroup NewGroup) = 0;

	virtual void TryActivateAbilityOnSpawn(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) const = 0;

	virtual void HandleActivationFailed(const FGameplayTagContainer& FailureReason) const = 0;

	/**
	 * Activate Ability as a batch rpc for an Ability that ‘activates, sends target data, and terminates’ in a single frame.
	 * @details More on ability batching:https://github.com/tranek/GASDocumentation?tab=readme-ov-file#4615-ability-batching
	 * 以批处理Rpc方式激活Ability，适用于一帧内“激活，发送目标数据，并结束”的Ability。
	 */
	UFUNCTION(BlueprintCallable, Category = "Ability|Net")
	virtual bool BatchRPCTryActivateAbility(FGameplayAbilitySpecHandle InAbilityHandle, bool EndAbilityImmediately) = 0;

	/**
	 * End ability externally.
	 * 外部结束技能。
	 */
	UFUNCTION(BlueprintCallable, Category="Ability")
	virtual void ExternalEndAbility() = 0;
};
