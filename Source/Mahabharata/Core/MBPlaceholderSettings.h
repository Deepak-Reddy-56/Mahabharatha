// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "MBPlaceholderSettings.generated.h"

class USkeletalMesh;
class UAnimInstance;

/**
 * PLACEHOLDER visuals used until original characters exist (Milestone E).
 *
 * Defaults (Config/DefaultGame.ini) point at Epic's UE5 Mannequin from the Third Person content pack.
 * That content is Epic-licensed and UE-only; it is NOT a final production asset (Docs/ASSET_REGISTER.csv, E1).
 * Edit under Project Settings > Game > Mahabharata Placeholders.
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Mahabharata Placeholders"))
class MAHABHARATA_API UMBPlaceholderSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	/** Applied to the player character only when its mesh component has no mesh assigned. */
	UPROPERTY(Config, EditAnywhere, Category = "Player")
	TSoftObjectPtr<USkeletalMesh> PlayerMesh;

	/** Animation Blueprint class applied together with PlayerMesh. */
	UPROPERTY(Config, EditAnywhere, Category = "Player")
	TSoftClassPtr<UAnimInstance> PlayerAnimClass;
};
