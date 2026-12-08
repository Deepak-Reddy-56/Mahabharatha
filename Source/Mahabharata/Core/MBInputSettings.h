// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "InputCoreTypes.h"
#include "MBInputSettings.generated.h"

/**
 * Default keyboard and mouse bindings.
 *
 * Edit in the editor under Project Settings > Game > Mahabharata Input. Changes are saved to
 * Config/DefaultInput.ini. MBDefaultInput::Build() turns these keys into Enhanced Input actions
 * and a mapping context at runtime (see Docs/DECISIONS.md, D-003).
 *
 * Defaults live in the constructor, not the .ini, so an empty .ini section still yields a playable game.
 */
UCLASS(Config = Input, DefaultConfig, meta = (DisplayName = "Mahabharata Input"))
class MAHABHARATA_API UMBInputSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UMBInputSettings();

	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> MoveForwardKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> MoveBackwardKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> MoveLeftKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> MoveRightKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> JumpKeys;

	/** Hold to sprint. */
	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> SprintKeys;

	/** Press to toggle between walking and jogging. */
	UPROPERTY(Config, EditAnywhere, Category = "Movement")
	TArray<FKey> ToggleWalkKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Combat")
	TArray<FKey> LightAttackKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Combat")
	TArray<FKey> HeavyAttackKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Combat")
	TArray<FKey> BlockKeys;

	UPROPERTY(Config, EditAnywhere, Category = "Combat")
	TArray<FKey> DodgeKeys;

	/** 2D look input. Must be a 2D axis key such as Mouse XY 2D-Axis. */
	UPROPERTY(Config, EditAnywhere, Category = "Camera")
	FKey LookKey;
};
