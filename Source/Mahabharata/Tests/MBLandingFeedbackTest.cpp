// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Core/MBMovementSettings.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBLandingFeedbackTest, "Mahabharata.MilestoneA.Movement.LandingFeedback",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMBLandingFeedbackTest::RunTest(const FString& Parameters)
{
    TestEqual(TEXT("Small steps produce no impact"), UMBMovementSettings::ImpactStrength(100.0f), 0.0f);
    TestEqual(TEXT("Hard impacts are bounded"), UMBMovementSettings::ImpactStrength(900.0f), 1.0f);
    TestTrue(TEXT("Normal jumps produce partial impact"), FMath::IsNearlyEqual(UMBMovementSettings::ImpactStrength(340.0f), 220.0f / 300.0f));
    TestEqual(TEXT("Pulse begins at zero"), UMBMovementSettings::LandingPulse(0.0f), 0.0f);
    TestEqual(TEXT("Pulse peaks early"), UMBMovementSettings::LandingPulse(0.25f), 1.0f);
    TestEqual(TEXT("Pulse ends at zero"), UMBMovementSettings::LandingPulse(1.0f), 0.0f);
    TestEqual(TEXT("Pulse clamps beyond recovery"), UMBMovementSettings::LandingPulse(2.0f), 0.0f);
    TestTrue(TEXT("Recovery decreases smoothly"), UMBMovementSettings::LandingPulse(0.5f) > UMBMovementSettings::LandingPulse(0.75f));
    return true;
}
#endif
