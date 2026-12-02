#include "ProceduralPedestrian.h"
#include "Components/CapsuleComponent.h"

AProceduralPedestrian::AProceduralPedestrian()
{
    PrimaryActorTick.bCanEverTick = true;
    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    Capsule->InitCapsuleSize(32.0f, 88.0f);
    SetRootComponent(Capsule);
}

void AProceduralPedestrian::BeginPlay()
{
    Super::BeginPlay();
    Origin = GetActorLocation();
    Heading = FMath::RandRange(-PI, PI);
}

void AProceduralPedestrian::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    DecisionTimer -= DeltaTime;
    if (DecisionTimer <= 0.0f)
    {
        DecisionTimer = FMath::RandRange(2.0f, 7.0f);
        Heading += FMath::RandRange(-1.1f, 1.1f);
    }

    FVector Delta(FMath::Cos(Heading) * WalkSpeed * DeltaTime, FMath::Sin(Heading) * WalkSpeed * DeltaTime, 0.0f);
    FVector Next = GetActorLocation() + Delta;

    if (FVector::Dist2D(Next, Origin) > WanderingRadius)
    {
        Heading = FMath::Atan2(Origin.Y - Next.Y, Origin.X - Next.X);
    }

    SetActorLocation(GetActorLocation() + Delta);
    SetActorRotation(FRotator(0.0f, FMath::RadiansToDegrees(Heading), 0.0f));
}
