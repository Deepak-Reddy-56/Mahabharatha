// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Combat/MBCombatComponent.h"
#include "Combat/MBCombatSettings.h"
#include "Combat/MBVitalsComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/OverlapResult.h"

UMBCombatComponent::UMBCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

void UMBCombatComponent::BeginPlay()
{
    Super::BeginPlay();
    Vitals = GetOwner()->FindComponentByClass<UMBVitalsComponent>();
    const auto* S = GetDefault<UMBCombatSettings>();
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
        if (Character->GetMesh()) AddTickPrerequisiteComponent(Character->GetMesh());
    if (!LightMontage) LightMontage = S->LightAttackAnimation.LoadSynchronous();
    if (!HeavyMontage) HeavyMontage = S->HeavyAttackAnimation.LoadSynchronous();
    if (!BlockMontage) BlockMontage = S->BlockAnimation.LoadSynchronous();
    if (!DodgeMontage) DodgeMontage = S->DodgeAnimation.LoadSynchronous();
    HitReactionMontage = S->HitReactionAnimation.LoadSynchronous();
    DeathMontage = S->DeathAnimation.LoadSynchronous();
}

void UMBCombatComponent::SetFeedback(const TCHAR* Message)
{
    ActionFeedback = FText::FromString(Message);
    FeedbackRemaining = 1.3f;
}

bool UMBCombatComponent::HasAnimation(UAnimMontage* Montage) const
{
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    return Montage && Character && Character->GetMesh() && Character->GetMesh()->GetAnimInstance();
}

bool UMBCombatComponent::PlayActionMontage(UAnimMontage* Montage, bool bLoop)
{
    if (!HasAnimation(Montage)) return false;
    ACharacter* Character = CastChecked<ACharacter>(GetOwner());
    UAnimInstance* Anim = Character->GetMesh()->GetAnimInstance();
    if (bLoop && Montage->GetSectionIndex(FName(TEXT("Hold"))) == INDEX_NONE) return false;
    if (Anim->Montage_Play(Montage) <= 0.f) return false;
    PlayingMontage = Montage;
    if (bLoop)
    {
        // The authored guard montage must contain a named Hold section.
        Anim->Montage_SetNextSection(FName(TEXT("Hold")), FName(TEXT("Hold")), Montage);
    }
    return true;
}

bool UMBCombatComponent::IsActionMontagePlaying() const
{
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    const UAnimInstance* Anim = Character && Character->GetMesh() ? Character->GetMesh()->GetAnimInstance() : nullptr;
    return PlayingMontage && Anim && Anim->Montage_IsPlaying(PlayingMontage);
}

void UMBCombatComponent::StopActionMontage()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (State == EMBCombatState::Dodging && Character)
    {
        FVector& Velocity = Character->GetCharacterMovement()->Velocity;
        Velocity.X = 0.f;
        Velocity.Y = 0.f;
    }
    if (PlayingMontage && Character && Character->GetMesh())
        if (UAnimInstance* Anim = Character->GetMesh()->GetAnimInstance())
            Anim->Montage_Stop(0.12f, PlayingMontage);
    PlayingMontage = nullptr;
}

void UMBCombatComponent::ClearPaidAttack()
{
    bAttackPaid = false;
    bHitWindowOpen = false;
    bHasSampledHand = false;
    CommittedDamage = 0.f;
    HitActors.Reset();
}

void UMBCombatComponent::Enter(EMBCombatState Next, float Duration)
{
    State = Next;
    Remaining = Duration;
}

void UMBCombatComponent::CancelAction()
{
    ClearPaidAttack();
    bQueuedLight = false;
    ComboIndex = 0;
    StopActionMontage();
    Enter(EMBCombatState::Idle);
}

bool UMBCombatComponent::Attack(bool bHeavyAttack)
{
    if (!Vitals || Vitals->IsDead()) return false;
    const auto* S = GetDefault<UMBCombatSettings>();
    const float Cost = bHeavyAttack ? S->HeavyCost : S->LightCost;
    if (!Vitals->CanSpendStamina(Cost))
    {
        SetFeedback(TEXT("Not enough stamina"));
        return false;
    }
    if (State == EMBCombatState::Recovery && !bHeavyAttack && !bHeavy)
    {
        bQueuedLight = true;
        return true; // Recheck and pay at actual commitment, never at buffer time.
    }
    if (State != EMBCombatState::Idle) return false;
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !Character->GetCharacterMovement()->IsMovingOnGround()) return false;
    UAnimMontage* Montage = bHeavyAttack ? HeavyMontage.Get() : LightMontage.Get();
    if (!PlayActionMontage(Montage) && !S->bAllowUnanimatedPrototype)
    {
        SetFeedback(TEXT("Attack animation not configured"));
        return false;
    }
    if (!Vitals->SpendStamina(Cost))
    {
        StopActionMontage();
        return false;
    }
    ClearPaidAttack();
    bAttackPaid = true;
    bHeavy = bHeavyAttack;
    CommittedDamage = FMath::Max(0.f, bHeavy ? S->HeavyDamage : S->LightDamage);
    Enter(EMBCombatState::Windup, FMath::Max(0.05f, bHeavy ? S->HeavyWindup : S->LightWindup));
    return true;
}

void UMBCombatComponent::OpenHitWindow(const UAnimMontage* Montage)
{
    if (!bAttackPaid || !Montage || Montage != PlayingMontage.Get() ||
        !Vitals || Vitals->IsDead() || State != EMBCombatState::Windup) return;
    bHitWindowOpen = true;
    bHasSampledHand = false;
    Enter(EMBCombatState::Active);
}

void UMBCombatComponent::CloseHitWindow(const UAnimMontage* Montage)
{
    if (!Montage || Montage != PlayingMontage.Get() || !bAttackPaid || State != EMBCombatState::Active) return;
    bHitWindowOpen = false;
    bHasSampledHand = false;
    Enter(EMBCombatState::Recovery);
}

void UMBCombatComponent::SetBlocking(bool bHeld)
{
    bBlockHeld = bHeld;
    if (!Vitals || Vitals->IsDead()) return;
    if (!bHeld && State == EMBCombatState::Blocking)
    {
        CancelAction();
        return;
    }
    if (!bHeld || State != EMBCombatState::Idle) return;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (!Vitals->CanSpendStamina(S->BlockCost))
    {
        SetFeedback(TEXT("Not enough stamina to guard"));
        return;
    }
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !Character->GetCharacterMovement()->IsMovingOnGround()) return;
    if (!PlayActionMontage(BlockMontage, true) && !S->bAllowUnanimatedPrototype)
    {
        SetFeedback(TEXT("Guard animation not configured"));
        return;
    }
    // The current full-body guard montage has planted feet. Do not translate it.
    if (ACharacter* GuardingCharacter = Cast<ACharacter>(GetOwner()))
    {
        GuardingCharacter->ConsumeMovementInputVector();
        GuardingCharacter->GetCharacterMovement()->StopMovementImmediately();
    }
    Enter(EMBCombatState::Blocking);
}

bool UMBCombatComponent::Dodge()
{
    // Non-input callers retain the neutral, facing-direction dodge.
    return DodgeInDirection(FVector::ZeroVector);
}

bool UMBCombatComponent::DodgeInDirection(const FVector& WorldDirection)
{
    if (!Vitals || Vitals->IsDead() || (State != EMBCombatState::Idle && State != EMBCombatState::Blocking)) return false;
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !Character->GetCharacterMovement()->IsMovingOnGround()) return false;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (!Vitals->CanSpendStamina(S->DodgeCost))
    {
        SetFeedback(TEXT("Not enough stamina"));
        return false;
    }
    if (!HasAnimation(DodgeMontage) && !S->bAllowUnanimatedPrototype)
    {
        SetFeedback(TEXT("Dodge animation not configured"));
        return false;
    }
    if (State == EMBCombatState::Blocking) CancelAction();
    if (!PlayActionMontage(DodgeMontage) && !S->bAllowUnanimatedPrototype)
    {
        SetFeedback(TEXT("Dodge animation could not play"));
        return false;
    }
    if (!Vitals->SpendStamina(S->DodgeCost)) { CancelAction(); return false; }
    DodgeDirection = WorldDirection.GetSafeNormal2D();
    if (DodgeDirection.IsNearlyZero()) DodgeDirection = Character->GetActorForwardVector();
    Character->ConsumeMovementInputVector();
    Character->GetCharacterMovement()->StopMovementImmediately();
    Character->SetActorRotation(DodgeDirection.Rotation());
    // Clear locomotion momentum before the roll. CharacterMovement owns all displacement and collision.
    Character->GetCharacterMovement()->Velocity = PlayingMontage ? FVector::ZeroVector : DodgeDirection * S->DodgeSpeed;
    Enter(EMBCombatState::Dodging, FMath::Max(0.1f, S->DodgeSeconds));
    return true;
}

bool UMBCombatComponent::IsFrontal(const FVector& Forward, const FVector& TowardAttacker, float HalfAngle)
{
    const FVector A = Forward.GetSafeNormal2D(), B = TowardAttacker.GetSafeNormal2D();
    return !A.IsNearlyZero() && !B.IsNearlyZero() &&
        FVector::DotProduct(A, B) >= FMath::Cos(FMath::DegreesToRadians(FMath::Clamp(HalfAngle, 0.f, 180.f)));
}

float UMBCombatComponent::ReceiveHit(float Damage, const AActor* Source)
{
    if (!Vitals || Vitals->IsDead() || !FMath::IsFinite(Damage) || Damage <= 0.f) return 0.f;
    const auto* S = GetDefault<UMBCombatSettings>();
    const bool bGuarded = State == EMBCombatState::Blocking && Source &&
        IsFrontal(GetOwner()->GetActorForwardVector(), Source->GetActorLocation() - GetOwner()->GetActorLocation(), S->BlockHalfAngle) &&
        Vitals->SpendStamina(S->BlockCost);
    if (bGuarded) Damage *= FMath::Clamp(S->BlockDamageFraction, 0.f, 1.f);
    const float Applied = Vitals->ApplyDamage(Damage);
    if (Vitals->IsDead())
    {
        CancelAction();
        Enter(EMBCombatState::Dead);
        if (ACharacter* Character = Cast<ACharacter>(GetOwner())) Character->GetCharacterMovement()->DisableMovement();
        PlayActionMontage(DeathMontage);
    }
    else if (Applied > 0.f && !bGuarded)
    {
        CancelAction();
        if (PlayActionMontage(HitReactionMontage)) Enter(EMBCombatState::Recovery);
    }
    return Applied;
}

void UMBCombatComponent::SweepTargets()
{
    // Paid action + active authored notify + live montage are mandatory in normal play.
    if (!bAttackPaid || !bHitWindowOpen || State != EMBCombatState::Active || !Vitals || Vitals->IsDead()) return;
    ACharacter* Owner = Cast<ACharacter>(GetOwner());
    if (!Owner || !GetWorld() || !Owner->GetMesh()) return;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (PlayingMontage && !IsActionMontagePlaying()) return;
    if (!PlayingMontage && !S->bAllowUnanimatedPrototype) return;
    USkeletalMeshComponent* Mesh = Owner->GetMesh();
    const FVector Origin = Owner->GetActorLocation();
    FCollisionQueryParams Query(SCENE_QUERY_STAT(MBCombatContact), false, Owner);
    FCollisionObjectQueryParams Objects(FCollisionObjectQueryParams::AllObjects);
    TArray<FOverlapResult> Hits;
    auto Contact = [&](const FVector& Point)
    {
        TArray<FOverlapResult> Sample;
        GetWorld()->OverlapMultiByObjectType(Sample, Point, FQuat::Identity, Objects, FCollisionShape::MakeSphere(15.f), Query);
        Hits.Append(Sample);
    };
    if (PlayingMontage)
    {
        if (!Mesh->DoesSocketExist(TEXT("hand_r")) || !Mesh->DoesSocketExist(TEXT("hand_l"))) return;
        const FVector Right = Mesh->GetSocketLocation(TEXT("hand_r"));
        const FVector Left = Mesh->GetSocketLocation(TEXT("hand_l"));
        // Sample between poses to reduce tunnelling at low frame rates.
        const auto SampleHand = [&](const FVector& From, const FVector& To)
        {
            const int32 Steps = FMath::Clamp(FMath::CeilToInt(FVector::Distance(From, To) / 10.0), 1, 16);
            for (int32 I = 0; I <= Steps; ++I) Contact(FMath::Lerp(From, To, float(I)/Steps));
        };
        SampleHand(bHasSampledHand ? PreviousRightHand : Right, Right);
        SampleHand(bHasSampledHand ? PreviousLeftHand : Left, Left);
        PreviousRightHand = Right;
        PreviousLeftHand = Left;
        bHasSampledHand = true;
    }
    else
    {
        Contact(Origin + Owner->GetActorForwardVector() * FMath::Max(20.f, S->Reach));
    }
    for (const FOverlapResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (!IsValid(Target) || Target == Owner || HitActors.Contains(TWeakObjectPtr<AActor>(Target))) continue;
        UMBVitalsComponent* TargetVitals = Target->FindComponentByClass<UMBVitalsComponent>();
        if (!TargetVitals || TargetVitals->IsDead()) continue;
        FHitResult Obstruction;
        if (GetWorld()->LineTraceSingleByChannel(Obstruction, Origin, Target->GetActorLocation(), ECC_Visibility, Query)
            && Obstruction.GetActor() != Target) continue;
        HitActors.Add(TWeakObjectPtr<AActor>(Target));
        if (UMBCombatComponent* Defense = Target->FindComponentByClass<UMBCombatComponent>())
            Defense->ReceiveHit(CommittedDamage, Owner);
        else TargetVitals->ApplyDamage(CommittedDamage);
    }
}

void UMBCombatComponent::FinishAction()
{
    const bool bChain = bQueuedLight;
    bQueuedLight = false;
    ClearPaidAttack();
    StopActionMontage();
    Enter(EMBCombatState::Idle);
    if (bChain)
    {
        ComboIndex = (ComboIndex + 1) % 2;
        if (Attack(false)) return;
    }
    ComboIndex = 0;
    if (bBlockHeld) SetBlocking(true);
}

void UMBCombatComponent::TickComponent(float Dt, ELevelTick TickType, FActorComponentTickFunction* Function)
{
    Super::TickComponent(Dt, TickType, Function);
    FeedbackRemaining = FMath::Max(0.f, FeedbackRemaining - Dt);
    if (FeedbackRemaining <= 0.f) ActionFeedback = FText::GetEmpty();
    if (!Vitals || Vitals->IsDead())
    {
        if (State != EMBCombatState::Dead)
        {
            CancelAction();
            Enter(EMBCombatState::Dead);
            if (ACharacter* Character = Cast<ACharacter>(GetOwner())) Character->GetCharacterMovement()->DisableMovement();
            PlayActionMontage(DeathMontage);
        }
        return;
    }
    if (State == EMBCombatState::Idle || State == EMBCombatState::Blocking) Vitals->Recover(Dt);
    if (State == EMBCombatState::Idle) return;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (State == EMBCombatState::Blocking)
    {
        if ((PlayingMontage && !IsActionMontagePlaying()) || !Vitals->CanSpendStamina(S->BlockCost))
            CancelAction();
        return;
    }
    if (PlayingMontage)
    {
        if (!IsActionMontagePlaying())
        {
            // Only a completed recovery may consume buffered input.
            if (State == EMBCombatState::Recovery || State == EMBCombatState::Dodging) FinishAction();
            else CancelAction();
            return;
        }
        if (State == EMBCombatState::Active) SweepTargets();
        if (State == EMBCombatState::Dodging)
        {
            ACharacter* Character = CastChecked<ACharacter>(GetOwner());
            UCharacterMovementComponent* Movement = Character->GetCharacterMovement();
            if (Movement->IsMovingOnGround())
            {
                const float Time = Character->GetMesh()->GetAnimInstance()->Montage_GetPosition(PlayingMontage);
                // Roll frames 2–27 cover push-off through the feet returning to the floor.
                // The remainder of the clip is the planted stand-up, with no extra travel.
                const float Phase = FMath::GetRangePct(FVector2f(2.f / 30.f, 27.f / 30.f), Time);
                const float Speed = Phase > 0.f && Phase < 1.f ? S->DodgeSpeed * FMath::Sin(PI * Phase) : 0.f;
                Movement->Velocity = DodgeDirection * Speed;
            }
        }
        return;
    }
    if (!S->bAllowUnanimatedPrototype) { CancelAction(); return; }
    // Explicit debug fallback only; still requires paid attack authorization.
    if (State == EMBCombatState::Active && Remaining > 0.f) SweepTargets();
    Remaining -= Dt;
    if (Remaining > 0.f) return;
    switch (State)
    {
        case EMBCombatState::Windup:
            if (!bAttackPaid) { CancelAction(); break; }
            bHitWindowOpen = true;
            Enter(EMBCombatState::Active, FMath::Max(0.05f, S->ActiveSeconds));
            SweepTargets();
            break;
        case EMBCombatState::Active:
            bHitWindowOpen = false;
            Enter(EMBCombatState::Recovery, FMath::Max(0.05f, bHeavy ? S->HeavyRecovery : S->LightRecovery));
            break;
        case EMBCombatState::Recovery:
        case EMBCombatState::Dodging:
            FinishAction();
            break;
        default: CancelAction(); break;
    }
}
