// Copyright (c) Mahabharata project founder. All rights reserved.
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MBVitalsComponent.generated.h"

UCLASS(ClassGroup=(Mahabharata), meta=(BlueprintSpawnableComponent))
class MAHABHARATA_API UMBVitalsComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="Vitals") float GetHealth() const { return Health; }
    UFUNCTION(BlueprintPure, Category="Vitals") float GetStamina() const { return Stamina; }
    UFUNCTION(BlueprintPure, Category="Vitals") bool IsDead() const { return Health <= 0.f; }
    UFUNCTION(BlueprintCallable, Category="Vitals") float ApplyDamage(float Amount);
    UFUNCTION(BlueprintPure, Category="Vitals") bool CanSpendStamina(float Amount) const;
    UFUNCTION(BlueprintCallable, Category="Vitals") bool SpendStamina(float Amount);
    void Recover(float DeltaSeconds);
    void ResetVitals();
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Vitals", meta=(ClampMin="1")) float MaxHealth = 100.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Vitals", meta=(ClampMin="1")) float MaxStamina = 100.f;
    UPROPERTY(EditDefaultsOnly, Category="Vitals", meta=(ClampMin="0")) float RegenPerSecond = 18.f;
    UPROPERTY(EditDefaultsOnly, Category="Vitals", meta=(ClampMin="0")) float RegenDelay = 0.7f;
protected:
    virtual void BeginPlay() override;
private:
    float Health = 100.f;
    float Stamina = 100.f;
    float RegenWait = 0.f;
};
