// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"

#include "GGA_AbilityTagRelationshipMapping.generated.h"

/**
 * Struct that defines the relationship between different ability tags
 * 此结构体用于定义不同技能标签之间的关系
 */
USTRUCT()
struct GENERICGAMEPLAYABILITIES_API FGGA_AbilityTagRelationship
{
	GENERATED_BODY()

	/**
	 * The ability these rules will apply to. It's "This ability".
	 * 此Tag用于定义下面的关系作用于哪个技能。在这里称为“此技能”
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTag AbilityTag;

	/**
	 * Abilities with these tags are blocked while this ability is active.
	 * 拥有这些标签的技能会在此技能激活时被阻挡。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTagContainer AbilityTagsToBlock;

	/**
	 * Abilities with these tags are cancelled when this ability is executed
	 * 拥有这些标签的技能会在此技能执行时被取消。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTagContainer AbilityTagsToCancel;

	/**
	 * This ability can only be activated if the activating actor/component has all of these tags
	 * 此技能只有在激活该技能的Actor/Component拥有所有这些标签时才能被激活。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTagContainer ActivationRequiredTags;

	/**
	 *  This ability is blocked if the activating actor/component has any of these tags
	 *  如果尝试激活该技能的Actor/Component拥有任意这些标签时，激活会被阻挡。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTagContainer ActivationBlockedTags;

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FString DevDescription;
	
	UPROPERTY(VisibleAnywhere, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;
#endif
};

USTRUCT()
struct FGGA_AbilityTagRelationshipsWithQuery
{
	GENERATED_BODY()

	/**
	 * Only considering these relationships when ActorTags matches this query.
	 * 只会在ActorTags满足此Tag查询时，才会考虑这儿配置的技能标签关系。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities")
	FGameplayTagQuery ActorTagQuery;

	UPROPERTY(EditAnywhere, Category = "GGA|Abilities", meta=(TitleProperty="EditorFriendlyName"))
	TArray<FGGA_AbilityTagRelationship> AbilityTagRelationships;

#if WITH_EDITORONLY_DATA
	UPROPERTY(VisibleAnywhere, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;
#endif
};


/** Mapping of how ability tags block or cancel other abilities */
UCLASS()
class GENERICGAMEPLAYABILITIES_API UGGA_AbilityTagRelationshipMapping : public UDataAsset
{
	GENERATED_BODY()

private:
	/**
	 * The list of relationships between different ability tags (which ones block or cancel others)
	 * 技能关系列表。
	 */
	UPROPERTY(EditAnywhere, Category = "GGA|Abilities", meta=(TitleProperty="EditorFriendlyName"))
	TArray<FGGA_AbilityTagRelationship> AbilityTagRelationships;

	/**
	 * Relationships with tag requirements.
	 * 满足特定条件时会应用的技能关系列表，
	 */
	UPROPERTY(EditAnywhere, Category = "GCS", meta=(TitleProperty="EditorFriendlyName"))
	TArray<FGGA_AbilityTagRelationshipsWithQuery> Layered;

public:
	/** Given a set of ability tags, parse the tag relationship and fill out tags to block and cancel */
	void GetAbilityTagsToBlockAndCancelV2(const FGameplayTagContainer& ActorTags, const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutTagsToBlock,
	                                      FGameplayTagContainer* OutTagsToCancel) const;

	/** Given a set of ability tags, parse the tag relationship and fill out tags to block and cancel */
	void GetAbilityTagsToBlockAndCancel(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutTagsToBlock, FGameplayTagContainer* OutTagsToCancel) const;

	/** Given a set of ability tags, add additional required and blocking tags */
	void GetRequiredAndBlockedActivationTagsV2(const FGameplayTagContainer& ActorTags, const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutActivationRequired,
	                                           FGameplayTagContainer* OutActivationBlocked) const;

	/** Given a set of ability tags, add additional required and blocking tags */
	void GetRequiredAndBlockedActivationTags(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutActivationRequired, FGameplayTagContainer* OutActivationBlocked) const;

	/** Returns true if the specified ability tags are canceled by the passed in action tag */
	bool IsAbilityCancelledByTag(const FGameplayTagContainer& AbilityTags, const FGameplayTag& ActionTag) const;

#if WITH_EDITOR
	virtual void PreSave(FObjectPreSaveContext SaveContext) override;
#endif
};
