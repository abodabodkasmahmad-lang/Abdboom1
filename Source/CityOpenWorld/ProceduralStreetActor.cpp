#include "ProceduralStreetActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

AProceduralStreetActor::AProceduralStreetActor()
{
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

float AProceduralStreetActor::StableNoise(int32 X, int32 Y) const
{
    const uint32 H = (uint32(X) * 374761393u) ^ (uint32(Y) * 668265263u) ^ (uint32(BlockSeed) * 1442695041u);
    const uint32 V = (H ^ (H >> 13)) * 1274126177u;
    return float((V ^ (V >> 16)) & 0xFFFF) / 65535.0f;
}

void AProceduralStreetActor::ClearGeneratedMeshes()
{
    for (UStaticMeshComponent* Mesh : RoadMeshes)
    {
        if (IsValid(Mesh)) Mesh->DestroyComponent();
    }
    RoadMeshes.Reset();
}

void AProceduralStreetActor::OnConstruction(const FTransform& Transform)
{
    ClearGeneratedMeshes();

    const int32 CountX = FMath::Max(1, FMath::FloorToInt(GridSize.X / BlockDistance));
    const int32 CountY = FMath::Max(1, FMath::FloorToInt(GridSize.Y / BlockDistance));

    for (int32 X = -CountX; X <= CountX; ++X)
    {
        UStaticMeshComponent* Vertical = NewObject<UStaticMeshComponent>(this);
        Vertical->SetupAttachment(SceneRoot);
        Vertical->SetRelativeLocation(FVector(X * BlockDistance, 0.0f, 1.0f));
        Vertical->SetRelativeScale3D(FVector(GridSize.Y / 100.0f, RoadWidth / 100.0f, 0.08f));
        Vertical->RegisterComponent();
        RoadMeshes.Add(Vertical);

        for (int32 Y = -CountY; Y <= CountY; ++Y)
        {
            UStaticMeshComponent* LaneMark = NewObject<UStaticMeshComponent>(this);
            LaneMark->SetupAttachment(SceneRoot);
            LaneMark->SetRelativeLocation(FVector(X * BlockDistance, Y * BlockDistance, 4.0f));
            LaneMark->SetRelativeScale3D(FVector(0.45f, 0.025f, 0.015f));
            LaneMark->RegisterComponent();
            RoadMeshes.Add(LaneMark);
        }
    }

    for (int32 Y = -CountY; Y <= CountY; ++Y)
    {
        UStaticMeshComponent* Horizontal = NewObject<UStaticMeshComponent>(this);
        Horizontal->SetupAttachment(SceneRoot);
        Horizontal->SetRelativeLocation(FVector(0.0f, Y * BlockDistance, 1.0f));
        Horizontal->SetRelativeScale3D(FVector(RoadWidth / 100.0f, GridSize.X / 100.0f, 0.08f));
        Horizontal->RegisterComponent();
        RoadMeshes.Add(Horizontal);
    }
}
