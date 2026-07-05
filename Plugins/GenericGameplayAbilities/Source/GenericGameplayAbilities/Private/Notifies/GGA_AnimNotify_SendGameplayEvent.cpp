// Copyright 2024 https://yuewu.dev/en  All Rights Reserved.


#include "Notifies/GGA_AnimNotify_SendGameplayEvent.h"
#include "Components/SkeletalMeshComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

void UGGA_AnimNotify_SendGameplayEvent::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (EventTag.IsValid() && MeshComp->GetOwner())
	{
		UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner());
		if (ASC == nullptr)
			return;
		FGameplayEventData EventData;
		EventData.Instigator = MeshComp->GetOwner();
		EventData.EventMagnitude = EventReference.GetNotify()->GetTime();
		EventData.EventTag = EventTag;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(),EventTag,EventData);
	}
}

FString UGGA_AnimNotify_SendGameplayEvent::GetNotifyName_Implementation() const
{
	FString NotifyName = FString::Format(TEXT("GameplayEvent:{0}"),{EventTag.GetTagName().ToString()});
	return NotifyName;
}
