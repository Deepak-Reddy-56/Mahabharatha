// Copyright (c) Mahabharata project founder. All rights reserved.
#include "Combat/MBTrainingDummy.h"
#include "Combat/MBVitalsComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMBTrainingDummy::AMBTrainingDummy()
{
    PrimaryActorTick.bCanEverTick = true;
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    SetRootComponent(Body);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Body->SetStaticMesh(Cube.Object);
    Body->SetWorldScale3D(FVector(0.55, 0.55, 1.8));
    Body->SetCollisionProfileName(TEXT("BlockAll"));
    Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
    Label->SetupAttachment(Body);
    Label->SetAbsolute(false, false, true);
    Label->SetRelativeLocation(FVector(0, 0, 65));
    Label->SetHorizontalAlignment(EHTA_Center);
    Label->SetWorldSize(25.f);
    Vitals = CreateDefaultSubobject<UMBVitalsComponent>(TEXT("Vitals"));
}
void AMBTrainingDummy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Vitals->IsDead())
    {
        ResetTimer += DeltaSeconds;
        if (ResetTimer >= 3.f) { Vitals->ResetVitals(); ResetTimer = 0.f; }
    }
    Label->SetText(FText::FromString(FString::Printf(TEXT("Training dummy: %.0f HP"), Vitals->GetHealth())));
}
