// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "AbilitySystemComponent.h"
#include "GGA_AbilitySet.h"
#include "GGA_AbilitySystemEnumLibrary.h"
#include "GGA_AbilitySystemStructLibrary.h"
#include "GGA_AbilitySystemComponent.generated.h"

class UGGA_AbilityTagRelationshipMapping;
class UGGA_GameplayAbility;
class UGGA_AbilitySet;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGGA_AbilitySystemInitializedSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGGA_AbilitySystemUninitializedSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGGA_OnAbilityActivatedSignature, const FGameplayAbilitySpecHandle, Handle, const UGameplayAbility*, Ability);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGGA_OnAbilityEndedSignature, FGameplayAbilitySpecHandle, Handle, UGameplayAbility*, Ability, bool, bWasCancelled);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGGA_OnAbilityFailedSignature, const UGameplayAbility*, Ability, const FGameplayTagContainer&, ReasonTags);

/**
 * AbilitySystemComponent的拓展
 */
UCLASS(ClassGroup=GGA, meta=(BlueprintSpawnableComponent))
class GENERICGAMEPLAYABILITIES_API UGGA_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

#pragma region Common

public:
	UGGA_AbilitySystemComponent(const FObjectInitializer& ObjectInitializer);

	/**
	 * Initialize ability system with new owner actor, grant startup AbilitySets etc.
	 * Should be called by the owning pawn to become the avatar of the ability system.
	 * @param InOwnerActor 
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Abilities")
	virtual void InitializeAbilitySystem(AActor* InOwnerActor, AActor* InAvatarActor);

	/**
	 * Should be called by the owning pawn to remove itself as the avatar of the ability system.
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Abilities")
	virtual void UninitializeAbilitySystem();

	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;

	UPROPERTY(BlueprintAssignable)
	FGGA_AbilitySystemInitializedSignature OnAbilitySystemInitialized;

	UPROPERTY(BlueprintAssignable)
	FGGA_AbilitySystemUninitializedSignature OnAbilitySystemUninitialized;

	//~UActorComponent interface
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	virtual void InitializeComponent() override;

	/** Called when Ability System Component is initialized from InitAbilityActorInfo */
	virtual void InitializeAbilitySets(AActor* InOwnerActor, AActor* InAvatarActor);

	virtual void InitializeAttributes(FGGA_AttributeGroupName GroupName, int32 Level, bool bInitialInit);

	/** Sends a gameplay event, also creates a prediction window */
	UFUNCTION(BlueprintCallable, Category = "GGA|Abilities", meta=(DisplayName="Send Gameplay Event To Actor (Replicated)"))
	void SendGameplayEventToActor_Replicated(AActor* Actor, FGameplayTag EventTag, FGameplayEventData Payload);

private:
	UFUNCTION(Server, Reliable, WithValidation, Category = "GGA|Abilities")
	void ServerSendGameplayEventToActor(AActor* Actor, FGameplayTag EventTag, FGameplayEventData Payload);

	UFUNCTION(NetMulticast, Reliable, Category = "GGA|Abilities")
	void MulticastSendGameplayEventToActor(AActor* Actor, FGameplayTag EventTag, FGameplayEventData Payload);

protected:
	virtual void PostInitProperties() override;

	void RegisterToGlobalAbilitySystem();
	void UnregisterToGlobalAbilitySystem();

	/**
	 * @brief The default abilities/GE/Attributes to this pawn.
	 * 该技能组件初始化时有的技能集、如果技能组件是放在PlayerState上的，就不要配置。只有放在Pawn上的技能组件才支持这个配置。
	*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GGA|Abilities")
	TArray<TObjectPtr<const UGGA_AbilitySet>> DefaultAbilitySets;

	/**
	 * Use this group name as Key to initialize GameplayAttribute defaults.
	 * @attention You must add a curve table matching the GroupName to the GlobalAttributeSetDefaultsTableNames in the AbilitySystemGlobals setting.
	 * Be sure to add the attribute sets that need to be initialized in DefaultAbilitySets.
	 * 使用此组名称作为Key来初始化GameplayAttribute的默认值。
	 * @注意 你必须在 AbilitySystemGlobals 设置中的 GlobalAttributeSetDefaultsTableNames 中添加与GroupName匹配的曲线表。同时你必须在DefaultAbilitySets中添加需要初始化的属性集。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GGA|Attributes")
	FGGA_AttributeGroupName AttributeSetInitializeGroupName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GGA|Attributes",meta=(ClampMin=1))
	int32 AttributeSetInitializeLevel{1};

private:
	UPROPERTY(VisibleInstanceOnly, Category = "GGA|Abilities")
	bool bAbilitySystemInitialized{false};

	UPROPERTY(VisibleInstanceOnly, Category = "GGA|Abilities")
	TArray<FGGA_AbilitySet_GrantedHandles> DefaultAbilitySet_GrantedHandles;

	UPROPERTY(VisibleInstanceOnly, Category = "GGA|Abilities")
	bool bRegisteredToGlobalAbilitySystem{false};

#pragma endregion

#pragma region AbilitiesActivation

public:
	bool IsActivationGroupBlocked(EGGA_AbilityActivationGroup Group) const;
	void AddAbilityToActivationGroup(EGGA_AbilityActivationGroup Group, UGameplayAbility* Ability);
	void RemoveAbilityFromActivationGroup(EGGA_AbilityActivationGroup Group, UGameplayAbility* Ability);

	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|Ability", Meta = (ExpandBoolAsExecs = "ReturnValue"))
	bool CanChangeActivationGroup(EGGA_AbilityActivationGroup NewGroup, UGameplayAbility* Ability) const;

	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "GGA|Ability", Meta = (ExpandBoolAsExecs = "ReturnValue"))
	bool ChangeActivationGroup(EGGA_AbilityActivationGroup NewGroup, UGameplayAbility* Ability);

	/**
	 * A generic callback anytime an ability is activated (started)
	 */
	UPROPERTY(BlueprintAssignable)
	FGGA_OnAbilityActivatedSignature OnAbilityActivated;

	/**
	 * Called with a failure reason when an ability fails to activate
	 * This event will call on server side and owning client side(if the ability support networking).
	 */
	UPROPERTY(BlueprintAssignable)
	FGGA_OnAbilityFailedSignature OnAbilityActivationFailed;

protected:
	virtual void NotifyAbilityActivated(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability) override;

	virtual void NotifyAbilityFailed(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason) override;

	/** Notify client that an ability failed to activate */
	UFUNCTION(Client, Unreliable)
	void ClientNotifyAbilityActivationFailed(const UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason);
	void ClientNotifyAbilityActivationFailed_Implementation(const UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason);

	virtual void HandleAbilityActivationFailed(const UGameplayAbility* Ability, const FGameplayTagContainer& FailureReason);

	/**
	 * Number of abilities running in each activation group.
	 * 每个激活组中运行的游戏性技能数量。
	 */
	int32 ActivationGroupCounts[(uint8)EGGA_AbilityActivationGroup::MAX];

#pragma endregion

public:
	typedef TFunctionRef<bool(const UGameplayAbility* Ability, FGameplayAbilitySpecHandle Handle)> TShouldCancelAbilityFunc;
	void CancelAbilitiesByFunc(TShouldCancelAbilityFunc ShouldCancelFunc, bool bReplicateCancelAbility);

	void CancelActivationGroupAbilities(EGGA_AbilityActivationGroup Group, UGameplayAbility* IgnoreAbility, bool bReplicateCancelAbility);

	UPROPERTY(BlueprintAssignable)
	FGGA_OnAbilityEndedSignature AbilityEndedEvent;

protected:
	virtual void NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, bool bWasCancelled) override;

	virtual void HandleChangeAbilityCanBeCanceled(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bCanBeCanceled) override;

public:
	/** Returns total time and remaining time for cooldown tags. Returns false if no active cooldowns found */
	UFUNCTION(BlueprintCallable, Category = "GGA|Abilities")
	bool GetCooldownRemainingForTags(FGameplayTagContainer CooldownTags, float& TimeRemaining, float& CooldownDuration);

	virtual bool ShouldDoServerAbilityRPCBatch() const override { return true; }

	/**
	 * If we can't batch SendTargetData or EndAbility with ActivateAbility because they don't happen in the same frame due to
	 * latent ability tasks for example, then batching doesn't help and we should just activate normally.
	 * Single shots (semi auto fire) combine ActivateAbility, SendTargetData, and EndAbility into one RPC instead of three.
	 * Full auto shots combine ActivateAbility and SendTargetData into one RPC instead of two for the first bullet. Each subsequent
	 * bullet is one RPC for SendTargetData. We then send one final RPC for the EndAbility when we're done firing.
	 * 尝试激活给定的技能Handle并将所有RPC合并为一个批次，只会合并发生在一帧的RPC。最适用于激活技能，发送目标数据和结束技能合并为1个rpc而不是3个。
	 * 再次一点，就是合并激活技能和发送目标数据为1个Rpc而不是2个然后在另外的RPC结束技能。
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|Abilities")
	virtual bool BatchRPCTryActivateAbility(FGameplayAbilitySpecHandle InAbilityHandle, bool EndAbilityImmediately);

protected:
	/**
	 * @brief GameplayEffectReplicationMode
	 * 游戏效果复制模式
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GGA|GameplayEffects")
	EGameplayEffectReplicationMode AbilitySystemReplicationMode;

public:
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|GameplayTags")
	FString GetOwnedGameplayTagsString();

	/** Looks at ability tags and gathers additional required and blocking tags */
	virtual void GetAdditionalActivationTagRequirements(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer& OutActivationRequired, FGameplayTagContainer& OutActivationBlocked) const;

	virtual void ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags,
	                                            bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags) override;

	/** Sets the current tag relationship mapping, if null it will clear it out */
	UFUNCTION(BlueprintCallable, Category = "GGA|Gameplay Tags")
	void SetTagRelationshipMapping(UGGA_AbilityTagRelationshipMapping* NewMapping);

protected:
	/**
	 * @brief If set, this table is used to look up tag relationships for activate and cancel
	 * 标记关系映射,如果设置了此值,就会根据它提供的标记信息来决定各个技能之间的相互阻挡/激活/取消.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GGA|Gameplay Tags")
	TObjectPtr<UGGA_AbilityTagRelationshipMapping> TagRelationshipMapping;

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "GGA|Attributes")
	FString GetOwnedGameplayAttributeSetString();

#pragma region TargetData

public:
	/** Gets the ability target data associated with the given ability handle and activation info */
	void GetAbilityTargetData(const FGameplayAbilitySpecHandle AbilityHandle, FGameplayAbilityActivationInfo ActivationInfo, FGameplayAbilityTargetDataHandle& OutTargetDataHandle);

#pragma endregion
};
