// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBGameMode.h"

#include "Characters/MBPlayerCharacter.h"
#include "Core/MBPlayerController.h"
#include "Combat/MBTrainingDummy.h"
#include "UI/MBCombatHUD.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AMBGameMode::AMBGameMode()
{
	DefaultPawnClass = AMBPlayerCharacter::StaticClass();
	PlayerControllerClass = AMBPlayerController::StaticClass();
	HUDClass = AMBCombatHUD::StaticClass();
}

void AMBGameMode::BeginPlay()
{
	Super::BeginPlay();
	// Opt-in so the original movement course remains suitable for regression.
	if (!GetWorld()->GetMapName().EndsWith(TEXT("L_Dev_Movement")) || !FParse::Param(FCommandLine::Get(), TEXT("MBCombatTraining"))) return;
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	GetWorld()->SpawnActor<AMBTrainingDummy>(FVector(350, 300, 92), FRotator(0,180,0), Params);
	GetWorld()->SpawnActor<AMBTrainingDummy>(FVector(350,-300, 92), FRotator(0,180,0), Params);
}
