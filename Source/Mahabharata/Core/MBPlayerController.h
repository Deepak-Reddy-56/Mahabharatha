// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/MBDefaultInput.h"
#include "GameFramework/PlayerController.h"
#include "MBPlayerController.generated.h"

/**
 * Owns the player's Enhanced Input actions and registers the mapping context.
 * The possessed pawn binds its handlers to GetInputActions() in SetupPlayerInputComponent().
 */
UCLASS()
class MAHABHARATA_API AMBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/**
	 * Builds the actions from UMBInputSettings on first call and returns the same objects afterwards.
	 * Safe to call before BeginPlay (pawn input setup can run first).
	 */
	const FMBInputActions& GetInputActions();

	/** Called once the controller has a local player. The reliable point to add input contexts. */
	virtual void ReceivedPlayer() override;

protected:
	virtual void BeginPlay() override;

	/** Lowest camera pitch in degrees (looking down). */
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = "-89.0", ClampMax = "0.0"))
	float ViewPitchMin = -65.0f;

	/** Highest camera pitch in degrees (looking up). */
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = "0.0", ClampMax = "89.0"))
	float ViewPitchMax = 40.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	int32 DefaultMappingPriority = 0;

private:
	/** Adds the default mapping context if this is a local controller with a player and it isn't added yet. */
	void AddDefaultMappingContext();

	UPROPERTY(Transient)
	FMBInputActions InputActions;
};
