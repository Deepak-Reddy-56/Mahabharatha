// Copyright (c) Mahabharata project founder. All rights reserved.
#include "UI/MBCombatHUD.h"
#include "Combat/MBVitalsComponent.h"
#include "Combat/MBCombatComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

void AMBCombatHUD::DrawHUD()
{
    Super::DrawHUD();
    APawn* Pawn = GetOwningPawn();
    if (!Pawn || !Canvas) return;
    const auto* Vitals = Pawn->FindComponentByClass<UMBVitalsComponent>();
    const auto* Combat = Pawn->FindComponentByClass<UMBCombatComponent>();
    if (!Vitals || !Combat) return;
    const float X = 30.f, Y = 30.f, W = 220.f, H = 12.f;
    DrawRect(FLinearColor(0.03f, 0.03f, 0.03f, 0.8f), X, Y, W, H);
    DrawRect(FLinearColor(0.7f, 0.12f, 0.1f), X, Y, W * FMath::Clamp(Vitals->GetHealth()/FMath::Max(1.f,Vitals->MaxHealth),0.f,1.f), H);
    DrawRect(FLinearColor(0.03f, 0.03f, 0.03f, 0.8f), X, Y+35.f, W, H);
    DrawRect(FLinearColor(0.15f, 0.65f, 0.2f), X, Y+35.f, W * FMath::Clamp(Vitals->GetStamina()/FMath::Max(1.f,Vitals->MaxStamina),0.f,1.f), H);
    DrawText(FString::Printf(TEXT("Health %.0f"), Vitals->GetHealth()), FLinearColor::White, X, Y+13.f);
    DrawText(FString::Printf(TEXT("Stamina %.0f"), Vitals->GetStamina()), FLinearColor::White, X, Y+48.f);
    DrawText(UEnum::GetValueAsString(Combat->GetState()), FLinearColor::White, X, Y+70.f);
    DrawText(TEXT("LMB light | E heavy | RMB guard | Alt dodge"), FLinearColor::White, X, Y+95.f);
    if (!Combat->GetActionFeedback().IsEmpty())
        DrawText(Combat->GetActionFeedback().ToString(), FLinearColor(1.f,0.65f,0.2f), X, Y+120.f);
}
