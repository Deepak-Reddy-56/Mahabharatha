// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBGameUserSettings.h"

#include "Engine/Engine.h"

UMBGameUserSettings* UMBGameUserSettings::Get()
{
	return GEngine ? Cast<UMBGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}

void UMBGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();
	MouseSensitivity = 1.0f;
	bInvertMouseY = false;
}

void UMBGameUserSettings::SetMouseSensitivity(float NewSensitivity)
{
	MouseSensitivity = FMath::Clamp(NewSensitivity, MinMouseSensitivity, MaxMouseSensitivity);
}
