// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MBGameMode.generated.h"

/**
 * Default game mode (set as GlobalDefaultGameMode in Config/DefaultEngine.ini).
 * Spawns AMBPlayerCharacter controlled by AMBPlayerController.
 * Checkpoints and encounter flow are added in later milestones.
 */
UCLASS()
class MAHABHARATA_API AMBGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMBGameMode();
	virtual void BeginPlay() override;
};
