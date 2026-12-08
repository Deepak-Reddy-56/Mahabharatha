// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Combat/MBHitWindowNotify.h"
#include "Combat/MBCombatComponent.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

void UMBHitWindowNotify::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
    float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
    if (MeshComp && MeshComp->GetOwner())
        if (auto* Combat = MeshComp->GetOwner()->FindComponentByClass<UMBCombatComponent>())
            Combat->OpenHitWindow(Cast<UAnimMontage>(Animation));
}
void UMBHitWindowNotify::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
    const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyEnd(MeshComp, Animation, EventReference);
    if (MeshComp && MeshComp->GetOwner())
        if (auto* Combat = MeshComp->GetOwner()->FindComponentByClass<UMBCombatComponent>())
            Combat->CloseHitWindow(Cast<UAnimMontage>(Animation));
}
