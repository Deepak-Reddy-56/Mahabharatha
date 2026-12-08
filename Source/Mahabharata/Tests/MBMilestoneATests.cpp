// Copyright (c) Mahabharata project founder. All rights reserved.
//
// Unreal automation tests for Milestone A. Run in the editor: Tools > Session Frontend > Automation,
// filter "Mahabharata". Or headless, see Docs/TEST_PLAN.md.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Core/MBDefaultInput.h"
#include "Core/MBGameUserSettings.h"
#include "Core/MBInputSettings.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "UObject/Package.h"

namespace MBTests
{
	constexpr EAutomationTestFlags Flags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** Runs a key press (raw value (1,0)) through a mapping's modifiers, like Enhanced Input does for a key. */
	FVector2D EvaluateKeyPress(const FEnhancedActionKeyMapping& Mapping)
	{
		FInputActionValue Value(FVector2D(1.0f, 0.0f));
		for (UInputModifier* Modifier : Mapping.Modifiers)
		{
			if (Modifier)
			{
				Value = Modifier->ModifyRaw(nullptr, Value, 0.0f);
			}
		}
		return Value.Get<FVector2D>();
	}

	const FEnhancedActionKeyMapping* FindMapping(const UInputMappingContext* Context, const UInputAction* Action, const FKey& Key)
	{
		for (const FEnhancedActionKeyMapping& Mapping : Context->GetMappings())
		{
			if (Mapping.Action == Action && Mapping.Key == Key)
			{
				return &Mapping;
			}
		}
		return nullptr;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBInputBuildsAllActions, "Mahabharata.MilestoneA.Input.BuildsAllActions", MBTests::Flags)
bool FMBInputBuildsAllActions::RunTest(const FString& Parameters)
{
	const UMBInputSettings* Settings = GetDefault<UMBInputSettings>();
	const FMBInputActions Actions = MBDefaultInput::Build(GetTransientPackage(), *Settings);

	if (!TestTrue(TEXT("All actions and the mapping context are created"), Actions.IsValid()))
	{
		return false;
	}

	TestTrue(TEXT("Move is Axis2D"), Actions.Move->ValueType == EInputActionValueType::Axis2D);
	TestTrue(TEXT("Look is Axis2D"), Actions.Look->ValueType == EInputActionValueType::Axis2D);
	TestTrue(TEXT("Jump is Boolean"), Actions.Jump->ValueType == EInputActionValueType::Boolean);
	TestTrue(TEXT("Sprint is Boolean"), Actions.Sprint->ValueType == EInputActionValueType::Boolean);
	TestTrue(TEXT("ToggleWalk is Boolean"), Actions.ToggleWalk->ValueType == EInputActionValueType::Boolean);

	auto CountValid = [](const TArray<FKey>& Keys)
	{
		return Keys.FilterByPredicate([](const FKey& Key) { return Key.IsValid(); }).Num();
	};
	const int32 Expected = CountValid(Settings->MoveForwardKeys) + CountValid(Settings->MoveBackwardKeys)
		+ CountValid(Settings->MoveLeftKeys) + CountValid(Settings->MoveRightKeys)
		+ CountValid(Settings->JumpKeys) + CountValid(Settings->SprintKeys) + CountValid(Settings->ToggleWalkKeys)
		+ CountValid(Settings->LightAttackKeys) + CountValid(Settings->HeavyAttackKeys)
		+ CountValid(Settings->BlockKeys) + CountValid(Settings->DodgeKeys)
		+ (Settings->LookKey.IsValid() ? 1 : 0);
	TestEqual(TEXT("One mapping per configured key"), Actions.MappingContext->GetMappings().Num(), Expected);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBInputMoveDirections, "Mahabharata.MilestoneA.Input.MoveDirections", MBTests::Flags)
bool FMBInputMoveDirections::RunTest(const FString& Parameters)
{
	// Use constructor defaults (W/A/S/D) regardless of what the project .ini contains.
	UMBInputSettings* Settings = NewObject<UMBInputSettings>(GetTransientPackage());
	Settings->MoveForwardKeys = { EKeys::W };
	Settings->MoveBackwardKeys = { EKeys::S };
	Settings->MoveLeftKeys = { EKeys::A };
	Settings->MoveRightKeys = { EKeys::D };

	const FMBInputActions Actions = MBDefaultInput::Build(GetTransientPackage(), *Settings);

	struct FCase { FKey Key; FVector2D Expected; const TCHAR* Name; };
	const FCase Cases[] = {
		{ EKeys::W, FVector2D(0.0f,  1.0f), TEXT("W -> forward (0, 1)") },
		{ EKeys::S, FVector2D(0.0f, -1.0f), TEXT("S -> backward (0, -1)") },
		{ EKeys::A, FVector2D(-1.0f, 0.0f), TEXT("A -> left (-1, 0)") },
		{ EKeys::D, FVector2D(1.0f,  0.0f), TEXT("D -> right (1, 0)") },
	};

	for (const FCase& Case : Cases)
	{
		const FEnhancedActionKeyMapping* Mapping = MBTests::FindMapping(Actions.MappingContext, Actions.Move, Case.Key);
		if (!TestNotNull(Case.Name, Mapping))
		{
			continue;
		}
		const FVector2D Result = MBTests::EvaluateKeyPress(*Mapping);
		TestTrue(Case.Name, Result.Equals(Case.Expected, KINDA_SMALL_NUMBER));
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBInputSkipsInvalidKeys, "Mahabharata.MilestoneA.Input.SkipsInvalidKeys", MBTests::Flags)
bool FMBInputSkipsInvalidKeys::RunTest(const FString& Parameters)
{
	UMBInputSettings* Settings = NewObject<UMBInputSettings>(GetTransientPackage());
	Settings->MoveForwardKeys = { EKeys::Invalid, EKeys::W };
	Settings->MoveBackwardKeys.Reset();
	Settings->MoveLeftKeys.Reset();
	Settings->MoveRightKeys.Reset();
	Settings->JumpKeys.Reset();
	Settings->SprintKeys.Reset();
	Settings->ToggleWalkKeys.Reset();
	Settings->LightAttackKeys.Reset();
	Settings->HeavyAttackKeys.Reset();
	Settings->BlockKeys.Reset();
	Settings->DodgeKeys.Reset();
	Settings->LookKey = EKeys::Invalid;

	const FMBInputActions Actions = MBDefaultInput::Build(GetTransientPackage(), *Settings);
	TestEqual(TEXT("Only the valid key is mapped"), Actions.MappingContext->GetMappings().Num(), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBUserSettingsSensitivityClamp, "Mahabharata.MilestoneA.Settings.SensitivityClamp", MBTests::Flags)
bool FMBUserSettingsSensitivityClamp::RunTest(const FString& Parameters)
{
	UMBGameUserSettings* Settings = NewObject<UMBGameUserSettings>(GetTransientPackage());

	Settings->SetMouseSensitivity(100.0f);
	TestEqual(TEXT("Clamped to max"), Settings->GetMouseSensitivity(), UMBGameUserSettings::MaxMouseSensitivity);

	Settings->SetMouseSensitivity(-3.0f);
	TestEqual(TEXT("Clamped to min"), Settings->GetMouseSensitivity(), UMBGameUserSettings::MinMouseSensitivity);

	Settings->SetMouseSensitivity(1.5f);
	TestEqual(TEXT("In-range value kept"), Settings->GetMouseSensitivity(), 1.5f);

	Settings->SetInvertMouseY(true);
	Settings->SetToDefaults();
	TestEqual(TEXT("Defaults restore sensitivity"), Settings->GetMouseSensitivity(), 1.0f);
	TestFalse(TEXT("Defaults restore invert"), Settings->GetInvertMouseY());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
