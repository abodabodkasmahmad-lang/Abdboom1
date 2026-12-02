#include "AshArenaEnvironment.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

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
    if (!Cube) return;

    // Playable compact city blockout. Replace proxy geometry/materials with licensed, authored assets for final art.
    const FLinearColor Asphalt(0.055f, 0.063f, 0.067f, 1.0f);
    const FLinearColor Sidewalk(0.27f, 0.27f, 0.25f, 1.0f);
    const FLinearColor Concrete(0.34f, 0.35f, 0.34f, 1.0f);
    const FLinearColor WindowTint(0.12f, 0.19f, 0.22f, 1.0f);
    const FLinearColor Yellow(0.78f, 0.57f, 0.25f, 1.0f);
    const FLinearColor Iron(0.075f, 0.085f, 0.09f, 1.0f);

    AddBlock(FVector(0, 0, -42), FVector(6000, 4800, 80), FRotator::ZeroRotator, Cube, FLinearColor(0.22f, 0.23f, 0.21f));

    // A compact street grid with separate sidewalks, road surfaces and broken lane markings.
    const TArray<float> VerticalRoads = {-2300.0f, -1150.0f, 0.0f, 1150.0f, 2300.0f};
    const TArray<float> HorizontalRoads = {-1700.0f, -550.0f, 600.0f, 1750.0f};
    for (float X : VerticalRoads)
    {
        AddBlock(FVector(X, 0, 1), FVector(330, 4200, 8), FRotator::ZeroRotator, Cube, Asphalt);
        for (float Side : {-1.0f, 1.0f})
        {
            AddBlock(FVector(X + Side * 205.0f, 0, 9), FVector(75, 4200, 22), FRotator::ZeroRotator, Cube, Sidewalk);
        }
        for (int32 Mark = 0; Mark < 16; ++Mark)
        {
            AddBlock(FVector(X + 4.0f, -1950.0f + Mark * 260.0f, 6), FVector(9, 112, 2), FRotator::ZeroRotator, Cube, Yellow);
        }
    }
    for (float Y : HorizontalRoads)
    {
        AddBlock(FVector(0, Y, 2), FVector(5600, 330, 8), FRotator::ZeroRotator, Cube, Asphalt);
        for (float Side : {-1.0f, 1.0f})
        {
            AddBlock(FVector(0, Y + Side * 205.0f, 10), FVector(5600, 75, 22), FRotator::ZeroRotator, Cube, Sidewalk);
        }
        for (int32 Mark = 0; Mark < 21; ++Mark)
        {
            AddBlock(FVector(-2700.0f + Mark * 265.0f, Y + 4.0f, 7), FVector(118, 8, 2), FRotator::ZeroRotator, Cube, Yellow);
        }
    }

    // Buildings occupy the blocks between streets. Variable massing and setbacks make a readable urban silhouette.
    const TArray<float> BlockX = {-1725.0f, -575.0f, 575.0f, 1725.0f};
    const TArray<float> BlockY = {-1125.0f, 25.0f, 1175.0f};
    const TArray<FLinearColor> Facades = {
        FLinearColor(.29f, .31f, .31f), FLinearColor(.36f, .32f, .27f),
        FLinearColor(.25f, .29f, .31f), FLinearColor(.39f, .37f, .33f)
    };
    for (int32 BX = 0; BX < BlockX.Num(); ++BX)
    {
        for (int32 BY = 0; BY < BlockY.Num(); ++BY)
        {
            const float X = BlockX[BX];
            const float Y = BlockY[BY];
            const float Height = 520.0f + ((BX * 7 + BY * 11) % 6) * 145.0f;
            const float Width = 720.0f + ((BX + BY) % 2) * 120.0f;
            const float Depth = 650.0f + ((BX * 2 + BY) % 3) * 70.0f;
            const FLinearColor Facade = Facades[(BX + BY) % Facades.Num()];

            AddBlock(FVector(X, Y, Height * .5f), FVector(Width, Depth, Height), FRotator::ZeroRotator, Cube, Facade);
            // Low storefront podium and roof parapet break up the large proxy masses.
            AddBlock(FVector(X, Y, 175), FVector(Width + 18, Depth + 18, 30), FRotator::ZeroRotator, Cube, FLinearColor(.18f, .19f, .18f));
            AddBlock(FVector(X, Y, Height + 16), FVector(Width + 30, Depth + 30, 32), FRotator::ZeroRotator, Cube, FLinearColor(.19f, .2f, .2f));

            // Repeated dark window bands are simple placeholders; production should use modular facade meshes and PBR atlases.
            const int32 Floors = FMath::Max(2, FMath::FloorToInt(Height / 190.0f));
            for (int32 Floor = 1; Floor < Floors; ++Floor)
            {
                const float Z = Floor * 185.0f;
                AddBlock(FVector(X, Y - Depth * .5f - 2, Z), FVector(Width * .76f, 8, 66), FRotator::ZeroRotator, Cube, WindowTint);
                AddBlock(FVector(X, Y + Depth * .5f + 2, Z), FVector(Width * .76f, 8, 66), FRotator::ZeroRotator, Cube, WindowTint);
            }

            // Street-level storefronts / awnings.
            AddBlock(FVector(X, Y - Depth * .5f - 30, 250), FVector(Width * .55f, 52, 18), FRotator::ZeroRotator, Cube,
                (BX + BY) % 2 == 0 ? FLinearColor(.38f, .16f, .1f) : FLinearColor(.12f, .25f, .27f));
        }
    }

    // Streetlights, poles and small lamps down the main avenues.
    for (int32 I = 0; I < 12; ++I)
    {
        const float Y = -1650.0f + I * 300.0f;
        const float Side = I % 2 == 0 ? -1.0f : 1.0f;
        const FVector Base(180.0f * Side, Y, 0);
        AddBlock(Base + FVector(0, 0, 190), FVector(12, 12, 380), FRotator::ZeroRotator, Cube, Iron);
        AddBlock(Base + FVector(-Side * 38, 0, 365), FVector(90, 12, 12), FRotator::ZeroRotator, Cube, Iron);
        AddBlock(Base + FVector(-Side * 78, 0, 350), FVector(38, 28, 12), FRotator::ZeroRotator, Cube, Yellow);
        UPointLightComponent* Lamp = NewObject<UPointLightComponent>(this);
        Lamp->SetupAttachment(SceneRoot);
        Lamp->SetRelativeLocation(Base + FVector(-Side * 78, 0, 335));
        Lamp->SetLightColor(FColor(255, 190, 132));
        Lamp->SetIntensity(850.0f);
        Lamp->SetAttenuationRadius(560.0f);
        Lamp->SetCastShadows(false);
        Lamp->RegisterComponent();
    }

    // Scattered crates / construction barriers along block edges, leaving roads open for future vehicles.
    for (int32 I = 0; I < 18; ++I)
    {
        const float X = -2050.0f + (I * 487.0f) % 4100.0f;
        const float Y = I % 2 == 0 ? -1480.0f : 1510.0f;
        const float S = 65.0f + (I % 4) * 18.0f;
        AddBlock(FVector(X, Y, S * .5f), FVector(S * 1.5f, S, S), FRotator(0, I * 13.0f, 0), Cube,
            I % 3 == 0 ? FLinearColor(.43f, .25f, .12f) : FLinearColor(.31f, .32f, .3f));
    }
}

void AAshArenaEnvironment::AddBlock(const FVector& Location, const FVector& Size, const FRotator& Rotation, UStaticMesh* Mesh, const FLinearColor& Color)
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
    if (UMaterialInstanceDynamic* DynamicMaterial = Part->CreateAndSetMaterialInstanceDynamic(0))
    {
        DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
        DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Color);
    }
}
