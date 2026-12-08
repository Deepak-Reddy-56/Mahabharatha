// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "MBDefaultInput.generated.h"

class UInputAction;
class UInputMappingContext;
class UMBInputSettings;

/** The set of Enhanced Input objects the player uses. Built once per player controller. */
USTRUCT()
struct MAHABHARATA_API FMBInputActions
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> MappingContext = nullptr;

	/** Axis2D. X = right (+) / left (-), Y = forward (+) / backward (-). */
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Move = nullptr;

	/** Axis2D. Raw mouse delta. X = yaw, Y = pitch (mouse up is positive). */
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Look = nullptr;

	/** Boolean. */
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Jump = nullptr;

	/** Boolean, held. */
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Sprint = nullptr;

	/** Boolean, pressed. */
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> ToggleWalk = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> LightAttack = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> HeavyAttack = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Block = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> Dodge = nullptr;

	bool IsValid() const
	{
		return MappingContext && Move && Look && Jump && Sprint && ToggleWalk && LightAttack && HeavyAttack && Block && Dodge;
	}
};

namespace MBDefaultInput
{
	/**
	 * Creates input actions and a mapping context from the key lists in Settings.
	 * The created objects are outered to Outer; keep them referenced through a UPROPERTY.
	 * Invalid (None) keys are skipped.
	 */
	MAHABHARATA_API FMBInputActions Build(UObject* Outer, const UMBInputSettings& Settings);
}
