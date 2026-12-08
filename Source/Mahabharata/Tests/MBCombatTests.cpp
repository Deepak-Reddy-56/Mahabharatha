// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Misc/AutomationTest.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Combat/MBVitalsComponent.h"
#include "Combat/MBCombatComponent.h"
#include "UObject/Package.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBVitalsTest, "Mahabharata.MilestoneB.Vitals",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMBVitalsTest::RunTest(const FString& Parameters)
{
    auto* V = NewObject<UMBVitalsComponent>(GetTransientPackage());
    V->ResetVitals();
    TestEqual(TEXT("Damage applied"), V->ApplyDamage(25.f),25.f);
    TestEqual(TEXT("Health reduced"), V->GetHealth(),75.f);
    TestEqual(TEXT("Negative damage rejected"), V->ApplyDamage(-1.f),0.f);
    TestTrue(TEXT("Spend stamina"), V->SpendStamina(80.f));
    TestFalse(TEXT("Overspend rejected"), V->SpendStamina(21.f));
    TestFalse(TEXT("Negative cost rejected"), V->SpendStamina(-1.f));
    V->Recover(0.5f);
    TestEqual(TEXT("Regen delayed"), V->GetStamina(),20.f);
    V->Recover(10.f);
    TestEqual(TEXT("Regen capped"), V->GetStamina(),100.f);
    TestEqual(TEXT("Lethal damage clamps"), V->ApplyDamage(1000.f),75.f);
    TestTrue(TEXT("Death"), V->IsDead());
    TestFalse(TEXT("Dead cannot spend"), V->SpendStamina(1.f));
    V->ResetVitals();
    TestFalse(TEXT("Reset restores health"), V->IsDead());
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBGuardAngleTest, "Mahabharata.MilestoneB.GuardAngle",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMBGuardAngleTest::RunTest(const FString& Parameters)
{
    TestTrue(TEXT("Front"), UMBCombatComponent::IsFrontal(FVector::ForwardVector,FVector::ForwardVector,65.f));
    TestFalse(TEXT("Back"), UMBCombatComponent::IsFrontal(FVector::ForwardVector,-FVector::ForwardVector,65.f));
    TestFalse(TEXT("Side"), UMBCombatComponent::IsFrontal(FVector::ForwardVector,FVector::RightVector,65.f));
    TestFalse(TEXT("Unknown direction"), UMBCombatComponent::IsFrontal(FVector::ForwardVector,FVector::ZeroVector,65.f));
    return true;
}
#endif
