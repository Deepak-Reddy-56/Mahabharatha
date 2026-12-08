// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBDefaultInput.h"

#include "Core/MBInputSettings.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Mahabharata.h"

namespace
{
	UInputAction* MakeAction(UObject* Outer, const TCHAR* BaseName, EInputActionValueType ValueType)
	{
		const FName UniqueName = MakeUniqueObjectName(Outer, UInputAction::StaticClass(), FName(BaseName));
		UInputAction* Action = NewObject<UInputAction>(Outer, UniqueName, RF_Transient);
		Action->ValueType = ValueType;
		return Action;
	}

	/** How a single key's 1D value is turned into the Move action's 2D value. */
	enum class EMoveDirection : uint8 { Forward, Backward, Left, Right };

	void MapMoveKeys(UInputMappingContext* Context, const UInputAction* Move, const TArray<FKey>& Keys, EMoveDirection Direction)
	{
		for (const FKey& Key : Keys)
		{
			if (!Key.IsValid())
			{
				continue;
			}

			FEnhancedActionKeyMapping& Mapping = Context->MapKey(Move, Key);

			// A key press arrives as (1, 0). Forward/backward move that value into Y.
			if (Direction == EMoveDirection::Forward || Direction == EMoveDirection::Backward)
			{
				UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(Context);
				Swizzle->Order = EInputAxisSwizzle::YXZ;
				Mapping.Modifiers.Add(Swizzle);
			}

			if (Direction == EMoveDirection::Backward || Direction == EMoveDirection::Left)
			{
				Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(Context));
			}
		}
	}

	void MapSimpleKeys(UInputMappingContext* Context, const UInputAction* Action, const TArray<FKey>& Keys)
	{
		for (const FKey& Key : Keys)
		{
			if (Key.IsValid())
			{
				Context->MapKey(Action, Key);
			}
		}
	}
}

FMBInputActions MBDefaultInput::Build(UObject* Outer, const UMBInputSettings& Settings)
{
	check(Outer);

	FMBInputActions Result;

	const FName ContextName = MakeUniqueObjectName(Outer, UInputMappingContext::StaticClass(), TEXT("IMC_MBDefault"));
	Result.MappingContext = NewObject<UInputMappingContext>(Outer, ContextName, RF_Transient);

	Result.Move = MakeAction(Outer, TEXT("IA_Move"), EInputActionValueType::Axis2D);
	Result.Look = MakeAction(Outer, TEXT("IA_Look"), EInputActionValueType::Axis2D);
	Result.Jump = MakeAction(Outer, TEXT("IA_Jump"), EInputActionValueType::Boolean);
	Result.Sprint = MakeAction(Outer, TEXT("IA_Sprint"), EInputActionValueType::Boolean);
	Result.ToggleWalk = MakeAction(Outer, TEXT("IA_ToggleWalk"), EInputActionValueType::Boolean);

	Result.LightAttack = MakeAction(Outer, TEXT("IA_LightAttack"), EInputActionValueType::Boolean);
	Result.HeavyAttack = MakeAction(Outer, TEXT("IA_HeavyAttack"), EInputActionValueType::Boolean);
	Result.Block = MakeAction(Outer, TEXT("IA_Block"), EInputActionValueType::Boolean);
	Result.Dodge = MakeAction(Outer, TEXT("IA_Dodge"), EInputActionValueType::Boolean);

	UInputMappingContext* Context = Result.MappingContext;
	MapMoveKeys(Context, Result.Move, Settings.MoveForwardKeys, EMoveDirection::Forward);
	MapMoveKeys(Context, Result.Move, Settings.MoveBackwardKeys, EMoveDirection::Backward);
	MapMoveKeys(Context, Result.Move, Settings.MoveLeftKeys, EMoveDirection::Left);
	MapMoveKeys(Context, Result.Move, Settings.MoveRightKeys, EMoveDirection::Right);

	if (Settings.LookKey.IsValid())
	{
		if (!Settings.LookKey.IsAxis2D())
		{
			UE_LOG(LogMahabharata, Warning, TEXT("MBInputSettings.LookKey '%s' is not a 2D axis; camera look will not work."),
				*Settings.LookKey.ToString());
		}
		Context->MapKey(Result.Look, Settings.LookKey);
	}

	MapSimpleKeys(Context, Result.Jump, Settings.JumpKeys);
	MapSimpleKeys(Context, Result.Sprint, Settings.SprintKeys);
	MapSimpleKeys(Context, Result.ToggleWalk, Settings.ToggleWalkKeys);

	MapSimpleKeys(Context, Result.LightAttack, Settings.LightAttackKeys);
	MapSimpleKeys(Context, Result.HeavyAttack, Settings.HeavyAttackKeys);
	MapSimpleKeys(Context, Result.Block, Settings.BlockKeys);
	MapSimpleKeys(Context, Result.Dodge, Settings.DodgeKeys);

	return Result;
}
