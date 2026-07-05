// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GGA_AbilitySystemEnumLibrary.h"
#include "GGA_AbilitySystemStructLibrary.h"
#include "GGA_GameplayAbilityInterface.h"
#include "Tickable.h"
#include "Abilities/GameplayAbility.h"
#include "GGA_GameplayAbility.generated.h"

class UGGA_AbilityCost;

DECLARE_STATS_GROUP(TEXT("GameplayAbility"), STATGROUP_GameplayAbility, STATCAT_Advanced)

/**
 * An extension of UGameplayAbility that you should inherit from to create new abilities.
 * UGameplayAbility的拓展，你应该继承自它以创建新的技能。
 */
UCLASS(Abstract)
class GENERICGAMEPLAYABILITIES_API UGGA_GameplayAbility : public UGameplayAbility, public FTickableGameObject, public IGGA_GameplayAbilityInterface
{
	GENERATED_BODY()

	friend class UGGA_AbilitySystemComponent;

public:
	UGGA_GameplayAbility(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Tick相关，更新每帧的逻辑
	virtual void Tick(float DeltaTime) override;

	// 获取统计ID
	virtual TStatId GetStatId() const override;

	// 判断是否可被Tick
	virtual bool IsTickable() const override;

	// 每帧调用的能力更新逻辑
	UFUNCTION(BlueprintNativeEvent, Category = "GGA|Ability")
	void AbilityTick(float DeltaTime);
	virtual void AbilityTick_Implementation(float DeltaTime);

	/** 
	 * 此技能所绑定的InputId是否被按下？ 
	 * Checks if the InputId bound to this ability is pressed.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Ability|Input")
	virtual bool IsInputPressed() const;

	// 获取与该技能相关的控制器
	UFUNCTION(BlueprintCallable, Category = "GGA|Ability")
	virtual AController* GetControllerFromActorInfo() const;

	virtual EGGA_AbilityActivationGroup GetActivationGroup() const override { return ActivationGroup; }
	virtual void SetActivationGroup(EGGA_AbilityActivationGroup NewGroup) override;

	virtual void TryActivateAbilityOnSpawn(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) const override;

	// 当技能激活失败时调用
	virtual void HandleActivationFailed(const FGameplayTagContainer& FailedReason) const override
	{
		OnActivationFailed(FailedReason);
	}

	/**
	 * Check if named container exists.
	 * 检查是否存在效果容器
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Ability|EffectContainer")
	virtual bool HasEffectContainer(FGameplayTag ContainerTag);

	/**
	 * Search for and make a gameplay effect container spec to be applied later, from the EffectContainerMap.
	 * 从效果容器Map中搜索并创建一个游戏效果容器规格，以便后续应用。
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Ability|EffectContainer", meta = (AutoCreateRefTerm = "EventData"))
	virtual FGGA_GameplayEffectContainerSpec MakeEffectContainerSpec(FGameplayTag ContainerTag, const FGameplayEventData& EventData, int32 OverrideGameplayLevel = -1);

	/**
	 * Applies a gameplay effect container, by creating and then applying the spec.
	 * 通过创建并应用规格来应用游戏效果容器。
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Ability|EffectContainer", meta = (AutoCreateRefTerm = "EventData"))
	virtual TArray<FActiveGameplayEffectHandle> ApplyEffectContainer(FGameplayTag ContainerTag, const FGameplayEventData& EventData, int32 OverrideGameplayLevel = -1);

protected:

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData = nullptr) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Ability")
	// 当技能激活失败时调用
	void OnActivationFailed(const FGameplayTagContainer& FailedReason) const;

	// Begin UGameplayAbility interface
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	                                const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual void SetCanBeCanceled(bool bCanBeCanceled) override;

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	/** 
	 * Called when this ability is granted to the ability system component.
	 * 当该技能被授予能力系统组件时调用。
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", DisplayName = "On Give Ability")
	void K2_OnGiveAbility();

	virtual void OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	/** 
	 * Called when this ability is removed from the ability system component.
	 * 当该技能从能力系统组件中移除时调用。
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", DisplayName = "On Remove Ability")
	void K2_OnRemoveAbility();

	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", DisplayName = "On Avatar Set")
	void K2_OnAvatarSet();

	virtual bool ShouldActivateAbility(ENetRole Role) const override;

	/**
	 * Override this to give blueprint a change to check if an ability should be activated for certain NetRole.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Ability", DisplayName = "Should Activate Ability")
	bool K2_ShouldActivateAbility(ENetRole Role) const;

	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability|Input", meta=(DisplayName="On Input Pressed"))
	void K2_OnInputPressed(const FGameplayAbilitySpecHandle Handle, FGameplayAbilityActorInfo ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo);

	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability|Input", meta=(DisplayName="On Input Released"))
	void K2_OnInputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo);

	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	UFUNCTION(BlueprintNativeEvent, Category = "Ability|Cost", meta=(DisplayName="On Check Cost"))
	bool K2_OnCheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo& ActorInfo) const;
	virtual bool K2_OnCheckCost_Implementation(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo& ActorInfo) const;

	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;

	virtual UGameplayEffect* GetCostGameplayEffect() const override;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ability|Cost", meta=(DisplayName="Get Cost Gameplay Effect "))
	TSubclassOf<UGameplayEffect> K2_GetCostGameplayEffect() const;

	/**
	 * Allow C++ and Blueprint Ability to add logic for additional consumption, such as ammo, inventory prop consumption, and so on.
	 * 允许C++和蓝图Ability添加额外的消耗的逻辑，比如弹药，库存道具消耗等。
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Ability|Cost", meta=(DisplayName="On Apply Cost"))
	void K2_OnApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo& ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const;
	virtual void K2_OnApplyCost_Implementation(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo& ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const;

	// End UGameplayAbility interface

	virtual void ApplyAbilityTagsToGameplayEffectSpec(FGameplayEffectSpec& Spec, FGameplayAbilitySpec* AbilitySpec) const override;
	virtual bool DoesAbilitySatisfyTagRequirements(const UAbilitySystemComponent& AbilitySystemComponent, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags,
	                                               FGameplayTagContainer* OptionalRelevantTags) const override;
	//~ End of UGameplayAbility interface

protected:
	// Defines the relationship between this ability activating and other abilities activating.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
	EGGA_AbilityActivationGroup ActivationGroup;

	/**
	 * Additional costs that must be paid to activate this ability
	 * @details Subclass from GGA_AbilityCost to create new type of cost. For example: inventory cost.
	 * 激活此能力必须支付的额外费用
	 * @细节 继承GGA_AbilityCost以创建新的消耗类型。比如：消耗库存道具。
	 */
	UPROPERTY(EditDefaultsOnly, Instanced, Category = "Costs")
	TArray<TObjectPtr<UGGA_AbilityCost>> AdditionalCosts;

	/**
	 * Loose Tags to apply to activating owner while this ability is active. These are not replicated and removed when ability ends
	 * 在此能力激活时应用于激活所有者的松散标签。这些标签不会被复制，并在能力结束时移除。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Tags")
	TArray<FGGA_GameplayTagCount> ActivationOwnedLooseTags;

	/** 
	 * 游戏效果容器Map,一个标签对应一个容器。
	 * 一个容器可以指定多个游戏效果。
	 * 同时可以选定(可选)一个TargetType用于决定这些效果应用在哪些目标上。
	 * 参考:https://github.com/tranek/GASDocumentation#concepts-ge-containers
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayEffects", meta=(ForceInlineRow))
	TMap<FGameplayTag, FGGA_GameplayEffectContainer> EffectContainerMap;

	/**
	 * Allow ability ticking, only when ability is instanced per actor and active.
	 * 开启Ability的Tick，只对InstancePerActor类Ability有效。仅在Ability激活中才会Tick
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	bool bEnableTick;

#pragma region Net

public:
	virtual bool BatchRPCTryActivateAbility(FGameplayAbilitySpecHandle InAbilityHandle, bool EndAbilityImmediately) override;

	virtual void ExternalEndAbility() override;

	/**
	 * Sending TargetData to server side from predicting client.
	 * 从Predicting客户端发送一个TargetData到服务端。
	 */
	UFUNCTION(BlueprintCallable, Category = "Ability|Net")
	virtual void SendTargetDataToServer(const FGameplayAbilityTargetDataHandle& TargetData);

#pragma endregion

#pragma region DataValidation
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
	virtual void PreSave(FObjectPreSaveContext SaveContext) override;
#endif

#pragma endregion
};
