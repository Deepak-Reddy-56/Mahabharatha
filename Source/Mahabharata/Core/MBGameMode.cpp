// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBGameMode.h"

#include "Characters/MBPlayerCharacter.h"
#include "Core/MBPlayerController.h"

AMBGameMode::AMBGameMode()
{
	DefaultPawnClass = AMBPlayerCharacter::StaticClass();
	PlayerControllerClass = AMBPlayerController::StaticClass();
}
