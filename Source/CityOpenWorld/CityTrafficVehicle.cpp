#include "CityTrafficVehicle.h"
#include "Components/StaticMeshComponent.h"

ACityTrafficVehicle::ACityTrafficVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    SetRootComponent(Body);
}

void ACityTrafficVehicle::BeginPlay()
{
    Super::BeginPlay();
    StartLocation = GetActorLocation();
}

void ACityTrafficVehicle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FVector Delta = bMoveForwardOnX ? FVector(CruiseSpeed * DeltaTime, 0.0f, 0.0f)
                                   : FVector(0.0f, CruiseSpeed * DeltaTime, 0.0f);
    FVector Next = GetActorLocation() + Delta;

    const float Distance = FVector::Dist2D(Next, StartLocation);
    if (Distance > RouteLength)
    {
        SetActorLocation(StartLocation);
    }
    else
    {
        SetActorLocation(Next);
    }
}
