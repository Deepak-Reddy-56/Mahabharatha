// Copyright (c) Mahabharata project founder. All rights reserved.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MBCombatHUD.generated.h"
UCLASS()
class MAHABHARATA_API AMBCombatHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
