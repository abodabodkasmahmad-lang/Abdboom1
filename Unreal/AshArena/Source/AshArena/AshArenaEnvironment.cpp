#include "AshArenaEnvironment.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

AAshArenaEnvironment::AAshArenaEnvironment()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
}

void AAshArenaEnvironment::BeginPlay()
{
    Super::BeginPlay();
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (!Cube || !Cylinder) return;

    // Engine primitives create a playable greybox without external assets; replace with authored modular stone meshes for final art.
    AddBlock(FVector(0, 0, -35), FVector(4800, 3600, 70), FRotator::ZeroRotator, Cube);
    for (int32 Side : {-1, 1})
    {
        for (int32 Index = 0; Index < 10; ++Index)
        {
            const float X = (Index - 4.5f) * 480.0f;
            const float Height = 360.0f + (Index % 3) * 45.0f;
            AddBlock(FVector(X, Side * 1750.0f, Height * .5f - 10), FVector(475, 180, Height), FRotator::ZeroRotator, Cube);
        }
        for (int32 Index = 0; Index < 7; ++Index)
        {
            const float Y = (Index - 3.0f) * 490.0f;
            AddBlock(FVector(Side * 2350.0f, Y, 230), FVector(180, 475, 460), FRotator::ZeroRotator, Cube);
        }
    }

    for (int32 XSide : {-1, 1})
    {
        for (int32 YSide : {-1, 1})
        {
            AddBlock(FVector(XSide * 1400.0f, YSide * 1050.0f, 250), FVector(150, 150, 500), FRotator::ZeroRotator, Cylinder);
            UPointLightComponent* Lantern = NewObject<UPointLightComponent>(this);
            Lantern->SetupAttachment(SceneRoot);
            Lantern->SetRelativeLocation(FVector(XSide * 1400.0f, YSide * 1050.0f, 420));
            Lantern->SetLightColor(FColor(255, 183, 111));
            Lantern->SetIntensity(1800.0f);
            Lantern->SetAttenuationRadius(900.0f);
            Lantern->SetCastShadows(false);
            Lantern->RegisterComponent();
        }
    }

    // Scattered stone debris around the perimeter, kept outside the combat lane.
    for (int32 I = 0; I < 26; ++I)
    {
        const float Side = I % 2 == 0 ? -1.0f : 1.0f;
        const float X = -2100.0f + (I * 317.0f) % 4200.0f;
        const float Y = Side * (1200.0f + (I % 4) * 125.0f);
        const float S = 45.0f + (I % 5) * 12.0f;
        AddBlock(FVector(X, Y, S * .35f), FVector(S * 1.4f, S, S * .7f), FRotator(0, I * 19.0f, I * 7.0f), Cube);
    }
}

void AAshArenaEnvironment::AddBlock(const FVector& Location, const FVector& Size, const FRotator& Rotation, UStaticMesh* Mesh)
{
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    Part->SetupAttachment(SceneRoot);
    Part->SetStaticMesh(Mesh);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeRotation(Rotation);
    Part->SetRelativeScale3D(Size / 100.0f);
    Part->SetCollisionProfileName(TEXT("BlockAll"));
    Part->SetCastShadow(true);
    Part->RegisterComponent();
}
