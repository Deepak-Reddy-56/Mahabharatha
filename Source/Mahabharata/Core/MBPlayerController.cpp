// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "Core/MBInputSettings.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"
#include "Mahabharata.h"

const FMBInputActions& AMBPlayerController::GetInputActions()
{
	if (!InputActions.IsValid())
	{
		InputActions = MBDefaultInput::Build(this, *GetDefault<UMBInputSettings>());
	}
	return InputActions;
}

void AMBPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();
	AddDefaultMappingContext();
}

void AMBPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (PlayerCameraManager)
	{
		PlayerCameraManager->ViewPitchMin = ViewPitchMin;
		PlayerCameraManager->ViewPitchMax = ViewPitchMax;
	}

	// At map load the local player is already set by now; when a controller is spawned mid-game,
	// BeginPlay can run before it is, and ReceivedPlayer() adds the context instead.
	AddDefaultMappingContext();
}

void AMBPlayerController::AddDefaultMappingContext()
{
	if (!IsLocalController() || !GetLocalPlayer())
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!InputSubsystem)
	{
		UE_LOG(LogMahabharata, Error, TEXT("Enhanced Input subsystem missing; is the EnhancedInput plugin enabled?"));
		return;
	}

	const UInputMappingContext* Context = GetInputActions().MappingContext;
	if (!InputSubsystem->HasMappingContext(Context))
	{
		InputSubsystem->AddMappingContext(Context, DefaultMappingPriority);
	}
}
