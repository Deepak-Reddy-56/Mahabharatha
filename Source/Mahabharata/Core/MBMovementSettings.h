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
	float JumpZVelocity = 340.0f;

	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.01"))
	float GravityScale = 1.50f;

	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AirControl = 0.15f;

	/** Horizontal speed lost per second when the player releases movement in the air. */
	UPROPERTY(Config, EditAnywhere, Category = "Jump", meta = (ClampMin = "0.0", Units = "cm/s^2"))
	float BrakingDecelerationFalling = 90.0f;
	/** Maximum camera dip at a hard landing, in cm. Zero disables camera feedback. */
	UPROPERTY(Config, EditAnywhere, Category = "Landing", meta = (ClampMin = "0.0", ClampMax = "6.0", Units = "cm"))
	float LandingCameraDip = 4.0f;

	/** Time for the visual impact to settle, without restricting movement. */
	UPROPERTY(Config, EditAnywhere, Category = "Landing", meta = (ClampMin = "0.1", ClampMax = "0.5", Units = "s"))
	float LandingRecoverySeconds = 0.22f;

	/** Normalize impact speed; small steps do not trigger a full landing response. */
	static float ImpactStrength(float DownwardSpeed)
	{
		return FMath::Clamp((DownwardSpeed - 120.0f) / 300.0f, 0.0f, 1.0f);
	}

	/** Smooth pulse: quick compression, slower recovery, zero at both ends. */
	static float LandingPulse(float Progress)
	{
		const float T = FMath::Clamp(Progress, 0.0f, 1.0f);
		const float Phase = T < 0.25f ? T / 0.25f : (1.0f - T) / 0.75f;
		return Phase * Phase * (3.0f - 2.0f * Phase);
	}
};
