// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Combat/MBCombatComponent.h"
#include "Combat/MBCombatSettings.h"
#include "Combat/MBVitalsComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Actor.h"
#include "CollisionQueryParams.h"
#include "Engine/OverlapResult.h"

UMBCombatComponent::UMBCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}
void UMBCombatComponent::BeginPlay()
{
    Super::BeginPlay();
    Vitals = GetOwner()->FindComponentByClass<UMBVitalsComponent>();
}
void UMBCombatComponent::Enter(EMBCombatState Next, float Duration)
{
    State = Next;
    Remaining = Duration;
}
bool UMBCombatComponent::Attack(bool bHeavyAttack)
{
    if (!Vitals || Vitals->IsDead()) return false;
    if (State == EMBCombatState::Recovery && !bHeavyAttack && !bHeavy)
    {
        bQueuedLight = true;
        return true;
    }
    if (State != EMBCombatState::Idle) return false;
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (Character && !Character->GetCharacterMovement()->IsMovingOnGround()) return false;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (!Vitals->SpendStamina(bHeavyAttack ? S->HeavyCost : S->LightCost)) return false;
    bHeavy = bHeavyAttack;
    HitActors.Reset();
    Enter(EMBCombatState::Windup, FMath::Max(0.05f, bHeavy ? S->HeavyWindup : S->LightWindup));
    return true;
}
void UMBCombatComponent::SetBlocking(bool bHeld)
{
    bBlockHeld = bHeld;
    if (!Vitals || Vitals->IsDead()) return;
    if (bHeld && State == EMBCombatState::Idle) Enter(EMBCombatState::Blocking);
    if (!bHeld && State == EMBCombatState::Blocking) Enter(EMBCombatState::Idle);
}
bool UMBCombatComponent::Dodge()
{
    if (!Vitals || Vitals->IsDead() || (State != EMBCombatState::Idle && State != EMBCombatState::Blocking)) return false;
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !Character->GetCharacterMovement()->IsMovingOnGround()) return false;
    const auto* S = GetDefault<UMBCombatSettings>();
    if (!Vitals->SpendStamina(S->DodgeCost)) return false;
    FVector Direction = Character->GetLastMovementInputVector().GetSafeNormal2D();
    if (Direction.IsNearlyZero()) Direction = Character->GetActorForwardVector();
    // Prototype dash, not a finished root-motion roll.
    Character->GetCharacterMovement()->Velocity = Direction * FMath::Max(0.f, S->DodgeSpeed);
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
    if (State == EMBCombatState::Blocking && Source &&
        IsFrontal(GetOwner()->GetActorForwardVector(), Source->GetActorLocation() - GetOwner()->GetActorLocation(), S->BlockHalfAngle) &&
        Vitals->SpendStamina(S->BlockCost))
        Damage *= FMath::Clamp(S->BlockDamageFraction, 0.f, 1.f);
    const float Applied = Vitals->ApplyDamage(Damage);
    if (Vitals->IsDead())
    {
        bQueuedLight = false;
        HitActors.Reset();
        Enter(EMBCombatState::Dead);
        if (ACharacter* Character = Cast<ACharacter>(GetOwner())) Character->GetCharacterMovement()->DisableMovement();
    }
    return Applied;
}
void UMBCombatComponent::SweepTargets()
{
    // Temporary forward contact volume until the actual sword and montage notifies are wired.
    AActor* Owner = GetOwner();
    if (!Owner || !GetWorld()) return;
    const auto* S = GetDefault<UMBCombatSettings>();
    const FVector Origin = Owner->GetActorLocation();
    const float Reach = FMath::Max(20.f, S->Reach);
    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(MBCombatPrototype), false, Owner);
    FCollisionObjectQueryParams Objects(FCollisionObjectQueryParams::AllObjects);
    GetWorld()->OverlapMultiByObjectType(Hits, Origin + Owner->GetActorForwardVector() * Reach * 0.5f,
        FQuat::Identity, Objects, FCollisionShape::MakeSphere(Reach * 0.5f), Query);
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
        const float Damage = bHeavy ? S->HeavyDamage : S->LightDamage;
        if (UMBCombatComponent* Defense = Target->FindComponentByClass<UMBCombatComponent>())
            Defense->ReceiveHit(Damage, Owner);
        else TargetVitals->ApplyDamage(Damage);
    }
}
void UMBCombatComponent::FinishAction()
{
    const bool bChain = bQueuedLight;
    bQueuedLight = false;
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
    if (!Vitals || Vitals->IsDead())
    {
        if (State != EMBCombatState::Dead)
        {
            bQueuedLight = false;
            HitActors.Reset();
            Enter(EMBCombatState::Dead);
            if (ACharacter* Character = Cast<ACharacter>(GetOwner())) Character->GetCharacterMovement()->DisableMovement();
        }
        return;
    }
    if (State == EMBCombatState::Idle || State == EMBCombatState::Blocking) Vitals->Recover(Dt);
    const auto* S = GetDefault<UMBCombatSettings>();
    if (State == EMBCombatState::Idle || State == EMBCombatState::Blocking) return;
    // Never sample an expired hit window after a long frame.
    if (State == EMBCombatState::Active && Remaining > 0.f) SweepTargets();
    Remaining -= Dt;
    if (Remaining > 0.f) return;
    switch (State)
    {
        case EMBCombatState::Windup:
            Enter(EMBCombatState::Active, FMath::Max(0.05f, S->ActiveSeconds));
            SweepTargets();
            break;
        case EMBCombatState::Active:
            Enter(EMBCombatState::Recovery, FMath::Max(0.05f, bHeavy ? S->HeavyRecovery : S->LightRecovery));
            break;
        case EMBCombatState::Recovery:
        case EMBCombatState::Dodging:
            FinishAction();
            break;
        default: break;
    }
}
