// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "ActiveGameplayEffectHandle.h"
#include "Engine/DataAsset.h"
#include "AttributeSet.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpecHandle.h"
#include "GGA_AbilitySet.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogGGA_AbilitySet, Log, All)

class UGameplayEffect;
class UGameplayAbility;
class UGAbilitySystemComponent;
class UObject;


/**
 *  FGGA_AbilitySet_GameplayAbility
 *
 *	Data used by the ability set to grant gameplay abilities.
 *	用于技能集赋予游戏技能的数据。
 */
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_AbilitySet_GameplayAbility
{
	GENERATED_BODY()

public:
	/**
	 * Gameplay ability to grant.
	 * 要赋予的技能Class。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA", BlueprintReadWrite, meta=(AllowAbstract=false))
	TSoftClassPtr<UGameplayAbility> Ability = nullptr;

	/**
	 * Level of ability to grant.
	 * 此技能的等级。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA", BlueprintReadWrite)
	int32 AbilityLevel = 1;

	/**
	 * The input id of this ability, It allows you to active ability/cancel by using PressInputId/ReleaseInputId from ability system component.
	 * 此技能的输入id，这样你就可以通过AbilitySystemComponent调用PressInputId/ReleaseInputId来激活和取消技能。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA", BlueprintReadWrite)
	int32 InputID = -1;

	/**
	 * Add any dynamic tags to ability if you want.
	 * 添加任意动态的标记到技能
	 */
	UPROPERTY(EditAnywhere, Category = "GGA", BlueprintReadWrite)
	FGameplayTagContainer DynamicTags;

#if WITH_EDITORONLY_DATA
	void MakeEditorFriendlyName();
	
	UPROPERTY(VisibleAnywhere, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;

	/**
	 * Uncheck it to prevent this ability grant to ability system component. It's editor only and only used for debugging purpose.
	 * 取消勾选可以临时禁止该技能被添加到技能系统组件，此选项仅在编辑器下有效且仅用于调试。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA")
	bool bAbilityEnabled{true};
#endif
};


/**
 *  FGGA_AbilitySet_GameplayEffect
 *	Data used by the ability set to grant gameplay effects.
 *	用于技能集赋予游戏效果的数据。
 */
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_AbilitySet_GameplayEffect
{
	GENERATED_BODY()

public:
	// Gameplay effect to grant.
	UPROPERTY(EditDefaultsOnly, Category = "GGA")
	TSoftClassPtr<UGameplayEffect> GameplayEffect = nullptr;

	// Level of gameplay effect to grant.
	UPROPERTY(EditDefaultsOnly, Category = "GGA")
	float EffectLevel = 1.0f;

#if WITH_EDITORONLY_DATA
	void MakeEditorFriendlyName();
	
	UPROPERTY(VisibleAnywhere, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;

	/**
	 * Uncheck it to prevent this effect add to ability system component. It's editor only and only used for debugging purpose.
	 * 取消勾选可以临时禁止该效果被添加到技能系统组件，此选项仅在编辑器下有效且仅用于调试。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA")
	bool bEffectEnabled{true};
#endif
};

/**
 *  FGGA_AbilitySet_AttributeSet
 *
 *	Data used by the ability set to grant attribute sets.
 *	用于技能集赋予游戏属性集的数据。
 */
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_AbilitySet_AttributeSet
{
	GENERATED_BODY()

public:
	/**
	 * Attribute Set to grant.
	 * 要赋予的属性集
	 */
	UPROPERTY(EditDefaultsOnly, Category = "GGA")
	TSoftClassPtr<UAttributeSet> AttributeSet;

#if WITH_EDITORONLY_DATA
	void MakeEditorFriendlyName();
	
	UPROPERTY(VisibleAnywhere, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;

	/**
	 * Uncheck it to prevent this attribute set add to ability system component. It's editor only and only used for debugging purpose.
	 * 取消勾选可以临时禁止该属性集被添加到技能系统组件，此选项仅在编辑器下有效且仅用于调试。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA")
	bool bAttributeSetEnabled{true};
#endif
};


/**
 * FGGA_AbilitySet_GrantedHandles
 *
 *	Data used to store handles to what has been granted by the ability set.
 *  用于存储通过赋予技能集时返回的数据。
 */
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_AbilitySet_GrantedHandles
{
	GENERATED_BODY()

public:
	void AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle);
	void AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle);
	void AddAttributeSet(UAttributeSet* Set);

	void TakeFromAbilitySystem(UAbilitySystemComponent* ASC);

protected:
	/**
	 * Handles to the granted abilities.
	 * 已经赋予的游戏技能的句柄。
	 */
	UPROPERTY(BlueprintReadOnly, Category="GGA")
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;

	/**
	 * Handles to the granted gameplay effects.
	 * 已经赋予的游戏效果的句柄。
	 */
	UPROPERTY(BlueprintReadOnly, Category="GGA")
	TArray<FActiveGameplayEffectHandle> GameplayEffectHandles;

	// Pointers to the granted attribute sets
	UPROPERTY()
	TArray<TObjectPtr<UAttributeSet>> GrantedAttributeSets;
};


/**
 * UGGA_AbilitySet
 * Non-mutable data asset used to grant gameplay abilities and gameplay effects and gameplay attributes.
 * 不可修改的数据资产，用于为AbilitySystemComponent赋予游戏技能，效果，和属性。
 */
UCLASS(BlueprintType, Const)
class GENERICGAMEPLAYABILITIES_API UGGA_AbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UGGA_AbilitySet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());


	void GiveToAbilitySystem(UAbilitySystemComponent* ASC, FGGA_AbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject = nullptr, int32 OverrideLevel = -1) const;

	/**
	 * Grants the ability set to the specified ability system component. The returned handles can be used later to take away anything that was granted.
	 * 赋予技能集到指定的技能系统组件。返回的Handles可以用来撤销此操作。
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySet", BlueprintAuthorityOnly)
	static FGGA_AbilitySet_GrantedHandles GiveAbilitySetToAbilitySystem(TSoftObjectPtr<UGGA_AbilitySet> AbilitySet, UAbilitySystemComponent* ASC, UObject* SourceObject, int32 OverrideLevel = -1);

	/**
	 * Remove granted ability sets from specified ability system component.
	 * 从指定的技能系统组件上移除已经赋予的技能集。
	 */
	UFUNCTION(BlueprintCallable, Category = "GGA|AbilitySet", BlueprintAuthorityOnly)
	static void TakeAbilitySetFromAbilitySystem(UPARAM(ref) FGGA_AbilitySet_GrantedHandles& GrantedHandles, UAbilitySystemComponent* ASC);

protected:
	/**
	 * Gameplay abilities to grant when this ability set is granted.
	 * 当此技能集被添加时，会赋予这里指定的游戏技能。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GGA|AbilitySet", meta=(TitleProperty=EditorFriendlyName, NoElementDuplicate))
	TArray<FGGA_AbilitySet_GameplayAbility> GrantedGameplayAbilities;

	/**
	 * Gameplay effects to grant when this ability set is granted.
	 * 当此技能集被添加时，会赋予这里指定的游戏效果。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GGA|AbilitySet", meta=(TitleProperty=EditorFriendlyName, NoElementDuplicate))
	TArray<FGGA_AbilitySet_GameplayEffect> GrantedGameplayEffects;

	/**
	 * Attribute sets to grant when this ability set is granted.
	 * 当此技能集被添加时，会赋予这里指定的游戏属性集。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GGA|AbilitySet", meta=(TitleProperty=EditorFriendlyName, NoElementDuplicate))
	TArray<FGGA_AbilitySet_AttributeSet> GrantedAttributes;

#if WITH_EDITOR
	virtual void PreSave(FObjectPreSaveContext SaveContext) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	virtual void PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent) override;
#endif
};
