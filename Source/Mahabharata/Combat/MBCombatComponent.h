// Copyright (c) Mahabharata project founder. All rights reserved.
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MBCombatComponent.generated.h"

class UMBVitalsComponent;
UENUM(BlueprintType)
enum class EMBCombatState : uint8 { Idle, Windup, Active, Recovery, Blocking, Dodging, Dead };

UCLASS(ClassGroup=(Mahabharata), meta=(BlueprintSpawnableComponent))
class MAHABHARATA_API UMBCombatComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UMBCombatComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    UFUNCTION(BlueprintPure, Category="Combat") EMBCombatState GetState() const { return State; }
    UFUNCTION(BlueprintPure, Category="Combat") bool IsHeavyAttack() const { return bHeavy; }
    UFUNCTION(BlueprintPure, Category="Combat") int32 GetComboIndex() const { return ComboIndex; }
    UFUNCTION(BlueprintCallable, Category="Combat") bool Attack(bool bHeavyAttack);
    UFUNCTION(BlueprintCallable, Category="Combat") void SetBlocking(bool bHeld);
    UFUNCTION(BlueprintCallable, Category="Combat") bool Dodge();
    float ReceiveHit(float Damage, const AActor* Source);
    static bool IsFrontal(const FVector& Forward, const FVector& TowardAttacker, float HalfAngle);
private:
    void Enter(EMBCombatState Next, float Duration = 0.f);
    void SweepTargets();
    void FinishAction();
    UPROPERTY(Transient) TObjectPtr<UMBVitalsComponent> Vitals;
    EMBCombatState State = EMBCombatState::Idle;
    float Remaining = 0.f;
    bool bHeavy = false;
    bool bQueuedLight = false;
    bool bBlockHeld = false;
    int32 ComboIndex = 0;
    TSet<TWeakObjectPtr<AActor>> HitActors;
};
