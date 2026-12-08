// Copyright (c) Mahabharata project founder. All rights reserved.
#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Animation/AnimMontage.h"
#include "MBCombatSettings.generated.h"

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Mahabharata Combat"))
class MAHABHARATA_API UMBCombatSettings : public UDeveloperSettings
{
    GENERATED_BODY()
public:
    virtual FName GetCategoryName() const override { return TEXT("Game"); }
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0")) float LightDamage = 25.f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0")) float HeavyDamage = 45.f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0")) float LightCost = 12.f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0")) float HeavyCost = 24.f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0.05")) float LightWindup = 0.15f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0.05")) float HeavyWindup = 0.35f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0.05")) float ActiveSeconds = 0.16f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0.05")) float LightRecovery = 0.32f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="0.05")) float HeavyRecovery = 0.55f;
    UPROPERTY(Config, EditAnywhere, Category="Attack", meta=(ClampMin="20")) float Reach = 85.f;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> LightAttackAnimation;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> HeavyAttackAnimation;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> BlockAnimation;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> DodgeAnimation;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> HitReactionAnimation;
    UPROPERTY(Config, EditAnywhere, Category="Animation") TSoftObjectPtr<UAnimMontage> DeathAnimation;
    // Debug-only opt-in. Normal play never deals invisible attacks.
    UPROPERTY(Config, EditAnywhere, Category="Animation") bool bAllowUnanimatedPrototype = false;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0")) float BlockCost = 15.f;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0", ClampMax="1")) float BlockDamageFraction = 0.2f;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0", ClampMax="180")) float BlockHalfAngle = 65.f;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0")) float DodgeCost = 20.f;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0.1")) float DodgeSeconds = 0.65f;
    UPROPERTY(Config, EditAnywhere, Category="Defense", meta=(ClampMin="0")) float DodgeSpeed = 420.f;
};
