// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "GGA_AbilitySystemStructLibrary.generated.h"

class UTargetingPreset;
class UGameplayEffect;


USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_AttributeGroupName
{
	GENERATED_BODY()

public:
	/**
	 * Required.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GGA")
	FName MainName{NAME_None};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GGA")
	FName SubName{NAME_None};

	bool IsValid() const { return !MainName.IsNone(); }

	FName GetName()const
	{
		FName Ref = MainName;
		if (!SubName.IsNone())
		{
			Ref = FName(*FString::Printf(TEXT("%s.%s"), *Ref.ToString(), *SubName.ToString()));
		}
		return Ref;
	}
};



USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_GameplayTagCount
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	FGameplayTag Tag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	int32 Count{0};
};

USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_GameplayTagArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	TArray<FGameplayTag> GameplayTags;

	FORCEINLINE FGameplayTagContainer GetGameplayTagContainer() const
	{
		return FGameplayTagContainer::CreateFromArray(GameplayTags);
	}

	FORCEINLINE static FGGA_GameplayTagArray CreateFromContainer(const FGameplayTagContainer& Container)
	{
		FGGA_GameplayTagArray TagArray;
		Container.GetGameplayTagArray(TagArray.GameplayTags);
		return TagArray;
	}
};

USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_GameplayEffectArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffects;
};


/**
* Struct defining a list of gameplay effects, a tag, and targeting info
*
* These containers are defined statically in blueprints or assets and then turn into Specs at runtime
*/
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_GameplayEffectContainer
{
	GENERATED_BODY()

public:
	FGGA_GameplayEffectContainer()
	{
	}

	/** Sets the way that targeting happens */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GGA")
	TObjectPtr<UTargetingPreset> TargetingPreset;

	/** List of gameplay effects to apply to the targets */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GGA")
	TArray<TSubclassOf<UGameplayEffect>> TargetGameplayEffectClasses;
};

/** A "processed" version of GameplayEffectContainer that can be passed around and eventually applied */
USTRUCT(BlueprintType)
struct GENERICGAMEPLAYABILITIES_API FGGA_GameplayEffectContainerSpec
{
	GENERATED_BODY()

public:
	FGGA_GameplayEffectContainerSpec()
	{
	}

	/** Computed target data */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	FGameplayAbilityTargetDataHandle TargetData;

	/** List of gameplay effects to apply to the targets */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GGA")
	TArray<FGameplayEffectSpecHandle> TargetGameplayEffectSpecs;

	/** Returns true if this has any valid effect specs */
	bool HasValidEffects() const;

	/** Returns true if this has any valid targets */
	bool HasValidTargets() const;

	/** Adds new targets to target data */
	void AddTargets(const TArray<FHitResult>& HitResults, const TArray<AActor*>& TargetActors);
};
