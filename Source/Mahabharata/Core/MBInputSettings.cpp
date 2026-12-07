// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Core/MBInputSettings.h"

UMBInputSettings::UMBInputSettings()
{
	MoveForwardKeys = { EKeys::W, EKeys::Up };
	MoveBackwardKeys = { EKeys::S, EKeys::Down };
	MoveLeftKeys = { EKeys::A, EKeys::Left };
	MoveRightKeys = { EKeys::D, EKeys::Right };
	JumpKeys = { EKeys::SpaceBar };
	SprintKeys = { EKeys::LeftShift };
	ToggleWalkKeys = { EKeys::LeftControl };
	LookKey = EKeys::Mouse2D;
}
