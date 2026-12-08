// Copyright (c) Mahabharata project founder. All rights reserved.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MBTrainingDummy.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;
class UMBVitalsComponent;
UCLASS()
class MAHABHARATA_API AMBTrainingDummy : public AActor
{
    GENERATED_BODY()
public:
    AMBTrainingDummy();
    virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> Label;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UMBVitalsComponent> Vitals;
    float ResetTimer = 0.f;
};
