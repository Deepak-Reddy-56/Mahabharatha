// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Combat/MBVitalsComponent.h"

void UMBVitalsComponent::BeginPlay()
{
    Super::BeginPlay();
    ResetVitals();
}
void UMBVitalsComponent::ResetVitals()
{
    Health = FMath::Max(1.f, MaxHealth);
    Stamina = FMath::Max(1.f, MaxStamina);
    RegenWait = 0.f;
}
float UMBVitalsComponent::ApplyDamage(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.f || IsDead()) return 0.f;
    const float Before = Health;
    Health = FMath::Max(0.f, Health - Amount);
    return Before - Health;
}
bool UMBVitalsComponent::CanSpendStamina(float Amount) const
{
    return FMath::IsFinite(Amount) && Amount >= 0.f && !IsDead() && Amount <= Stamina;
}
bool UMBVitalsComponent::SpendStamina(float Amount)
{
    if (!CanSpendStamina(Amount)) return false;
    Stamina -= Amount;
    if (Amount > 0.f) RegenWait = FMath::Max(0.f, RegenDelay);
    return true;
}
void UMBVitalsComponent::Recover(float DeltaSeconds)
{
    if (IsDead() || !FMath::IsFinite(DeltaSeconds) || DeltaSeconds <= 0.f) return;
    const float Remaining = FMath::Max(0.f, DeltaSeconds - RegenWait);
    RegenWait = FMath::Max(0.f, RegenWait - DeltaSeconds);
    Stamina = FMath::Min(FMath::Max(1.f, MaxStamina), Stamina + Remaining * FMath::Max(0.f, RegenPerSecond));
}
