// Copyright (c) Mahabharata project founder. All rights reserved.
#if WITH_EDITOR
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequence.h"
#include "AnimationBlueprintLibrary.h"
#include "AnimGraphNode_Root.h"
#include "AnimGraphNode_Slot.h"
#include "AssetToolsModule.h"
#include "Combat/MBHitWindowNotify.h"
#include "EdGraph/EdGraph.h"
#include "Editor.h"
#include "Factories/AnimMontageFactory.h"
#include "HAL/IConsoleManager.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Subsystems/EditorAssetSubsystem.h"

namespace
{
const TCHAR* CombatFolder = TEXT("/Game/Combat/Animations");
const FName DefaultSlot(TEXT("DefaultSlot"));
const FName ContactTrack(TEXT("MB Contact"));
const FName HoldSection(TEXT("Hold"));

bool HasSlotOnPosePath(const UEdGraphNode* Node, TSet<const UEdGraphNode*>& Seen)
{
    if (Seen.Contains(Node)) return false;
    Seen.Add(Node);
    const auto* Slot = Cast<UAnimGraphNode_Slot>(Node);
    if (Slot && Slot->Node.SlotName == DefaultSlot) return true;
    for (const UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin->Direction != EGPD_Input || Pin->PinType.PinCategory != TEXT("struct")) continue;
        for (const UEdGraphPin* Link : Pin->LinkedTo)
            if (HasSlotOnPosePath(Link->GetOwningNode(), Seen)) return true;
    }
    return false;
}

bool EnsureSlot(UEditorAssetSubsystem& Assets)
{
    auto* Blueprint = LoadObject<UAnimBlueprint>(nullptr, TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed"));
    if (!Blueprint) return false;
    TArray<UEdGraph*> Graphs;
    Blueprint->GetAllGraphs(Graphs);
    for (UEdGraph* Graph : Graphs)
    {
        TArray<UAnimGraphNode_Root*> Roots;
        Graph->GetNodesOfClass(Roots);
        if (Graph->GetFName() != TEXT("AnimGraph") || Roots.Num() != 1) continue;
        UAnimGraphNode_Root* Root = Roots[0];
        TSet<const UEdGraphNode*> Seen;
        if (HasSlotOnPosePath(Root, Seen)) return true;
        UEdGraphPin* Result = Root->FindPin(TEXT("Result"));
        if (!Result || Result->LinkedTo.Num() != 1) return false;
        UEdGraphPin* Source = Result->LinkedTo[0];
        Blueprint->Modify();
        Graph->Modify();
        FGraphNodeCreator<UAnimGraphNode_Slot> Creator(*Graph);
        auto* Slot = Creator.CreateNode();
        Slot->Node.SlotName = DefaultSlot;
        Slot->NodePosX = Root->NodePosX - 180;
        Slot->NodePosY = Root->NodePosY;
        Creator.Finalize();
        Result->BreakLinkTo(Source);
        if (!Graph->GetSchema()->TryCreateConnection(Source, Slot->FindPin(TEXT("Source"))) ||
            !Graph->GetSchema()->TryCreateConnection(Slot->FindPin(TEXT("Pose")), Result)) return false;
        FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
        FKismetEditorUtilities::CompileBlueprint(Blueprint);
        return Blueprint->Status != BS_Error && Assets.SaveLoadedAsset(Blueprint);
    }
    return false;
}

struct FMontageSpec
{
    const TCHAR* Name;
    const TCHAR* Clip;
    float ContactStart = 0.f;
    float ContactEnd = 0.f;
};

bool AuthorMontage(UEditorAssetSubsystem& Assets, const FMontageSpec& Spec)
{
    auto* Sequence = LoadObject<UAnimSequence>(nullptr, *FString::Printf(TEXT("%s/%s.%s"), CombatFolder, Spec.Clip, Spec.Clip));
    if (!Sequence) return false;
    const FString Path = FString::Printf(TEXT("%s/%s"), CombatFolder, Spec.Name);
    auto* Montage = Assets.DoesAssetExist(Path) ? Cast<UAnimMontage>(Assets.LoadAsset(Path)) : nullptr;
    if (!Montage)
    {
        auto* Factory = NewObject<UAnimMontageFactory>();
        Factory->SourceAnimation = Sequence;
        Factory->TargetSkeleton = Sequence->GetSkeleton();
        Montage = Cast<UAnimMontage>(FAssetToolsModule::GetModule().Get().CreateAsset(Spec.Name, CombatFolder, UAnimMontage::StaticClass(), Factory));
    }
    if (!Montage || Montage->SlotAnimTracks.Num() != 1 || Montage->CompositeSections.Num() != 1) return false;
    Montage->Modify();
    Montage->BlendIn.SetBlendTime(0.07f);
    Montage->BlendOut.SetBlendTime(0.12f);
    Montage->SlotAnimTracks[0].SlotName = DefaultSlot;
    if (FCString::Strcmp(Spec.Name, TEXT("AM_Block")) == 0)
    {
        // The first two jab frames retain the feet and rear hand within 0.02 cm.
        FAnimSegment& Segment = Montage->SlotAnimTracks[0].AnimTrack.AnimSegments[0];
        Segment.AnimStartTime = 0.f;
        Segment.AnimEndTime = 1.f / 30.f;
        Segment.AnimPlayRate = Segment.AnimEndTime / 0.45f;
        Montage->SetCompositeLength(Segment.GetLength());
        Montage->CompositeSections[0].SectionName = HoldSection;
        Montage->CompositeSections[0].NextSectionName = HoldSection;
    }
    if (FCString::Strcmp(Spec.Name, TEXT("AM_Dodge")) == 0) Montage->RateScale = 1.55f;
    if (FCString::Strcmp(Spec.Name, TEXT("AM_Death")) == 0) Montage->bEnableAutoBlendOut = false;
    if (Spec.ContactEnd > Spec.ContactStart)
    {
        if (UAnimationBlueprintLibrary::IsValidAnimNotifyTrackName(Montage, ContactTrack))
            UAnimationBlueprintLibrary::RemoveAnimationNotifyTrack(Montage, ContactTrack);
        UAnimationBlueprintLibrary::AddAnimationNotifyTrack(Montage, ContactTrack);
        auto* Notify = UAnimationBlueprintLibrary::AddAnimationNotifyStateEvent(Montage, ContactTrack,
            Spec.ContactStart, Spec.ContactEnd - Spec.ContactStart, UMBHitWindowNotify::StaticClass());
        if (!Notify || Montage->Notifies.Num() != 1) return false;
        Montage->Notifies[0].MontageTickType = EMontageNotifyTickType::BranchingPoint;
    }
    Montage->PostEditChange();
    Montage->RefreshCacheData();
    Montage->MarkPackageDirty();
    return Assets.SaveLoadedAsset(Montage);
}

void AuthorCombatMontages()
{
    auto* Assets = GEditor->GetEditorSubsystem<UEditorAssetSubsystem>();
    if (!Assets || !EnsureSlot(*Assets))
    {
        UE_LOG(LogTemp, Error, TEXT("ABP_Unarmed has no usable DefaultSlot output path."));
        return;
    }
    UE_LOG(LogTemp, Display, TEXT("Verified DefaultSlot on the ABP_Unarmed output pose path."));
    constexpr FMontageSpec Specs[] = {
        { TEXT("AM_PunchLight"), TEXT("AS_Punch_Jab"), 5.f / 30.f, 11.f / 30.f },
        { TEXT("AM_PunchHeavy"), TEXT("AS_Punch_Cross"), 7.f / 30.f, 16.f / 30.f },
        { TEXT("AM_Dodge"), TEXT("AS_Roll") },
        { TEXT("AM_Block"), TEXT("AS_Punch_Jab") },
        { TEXT("AM_HitReaction"), TEXT("AS_Hit_Chest") },
        { TEXT("AM_Death"), TEXT("AS_Death01") },
    };
    for (const FMontageSpec& Spec : Specs)
    {
        if (!AuthorMontage(*Assets, Spec))
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to author %s."), Spec.Name);
            return;
        }
    }
    UE_LOG(LogTemp, Display, TEXT("Saved six Manny combat montages."));
}

FAutoConsoleCommand AuthorCombatMontagesCommand(TEXT("MB.AuthorCombatMontages"),
    TEXT("Rebuild the training combat montages from the retargeted Manny sequences."),
    FConsoleCommandDelegate::CreateStatic(&AuthorCombatMontages));
}
#endif
