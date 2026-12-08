// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "Engine/DeveloperSettings.h"
#include "MBMovementSettings.generated.h"

/** Flat-ground jump tuning for the player, saved in DefaultGame.ini. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Mahabharata Movement"))
class MAHABHARATA_API UMBMovementSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.0", Units = "cm/s"))
	float JumpZVelocity = 410.0f;

	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.01"))
	float GravityScale = 1.45f;

	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AirControl = 0.25f;

	/** Horizontal speed lost per second when the player releases movement in the air. */
	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.0", Units = "cm/s^2"))
	float BrakingDecelerationFalling = 90.0f;
};
