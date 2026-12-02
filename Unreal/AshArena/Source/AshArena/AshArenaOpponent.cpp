#include "AshArenaOpponent.h"
#include "AshFighterCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

AAshArenaOpponent::AAshArenaOpponent()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCharacterMovement()->MaxWalkSpeed = 230.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0, 420, 0);
    UStaticMesh* CapsuleMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Capsule.Capsule"));
    UStaticMesh* SphereMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (CapsuleMesh)
    {
        Torso = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OpponentTorso"));
        Torso->SetupAttachment(GetRootComponent());
        Torso->SetStaticMesh(CapsuleMesh);
        Torso->SetRelativeLocation(FVector(0, 0, 5));
        Torso->SetRelativeScale3D(FVector(.48f, .48f, .72f));
        Torso->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (SphereMesh)
    {
        Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OpponentHead"));
        Head->SetupAttachment(GetRootComponent());
        Head->SetStaticMesh(SphereMesh);
        Head->SetRelativeLocation(FVector(0, 0, 74));
        Head->SetRelativeScale3D(FVector(.24f));
        Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AAshArenaOpponent::BeginPlay()
{
    Super::BeginPlay();
    if (Torso)
    {
        UMaterialInstanceDynamic* Material = Torso->CreateAndSetMaterialInstanceDynamic(0);
        if (Material) Material->SetVectorParameterValue(TEXT("Color"), FLinearColor(.32f, .12f, .09f));
    }
}

void AAshArenaOpponent::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (StaggerTime > 0.0f) { StaggerTime -= DeltaSeconds; return; }
    AAshFighterCharacter* Player = Cast<AAshFighterCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player) return;
    FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    ToPlayer.Z = 0.0f;
    const float Distance = ToPlayer.Size();
    if (Distance > 150.0f)
    {
        ToPlayer.Normalize();
        AddMovementInput(ToPlayer, 0.65f);
        SetActorRotation(FMath::RInterpTo(GetActorRotation(), ToPlayer.Rotation(), DeltaSeconds, 5.0f));
    }
    else if (GetWorld()->GetTimeSeconds() >= NextAttackTime)
    {
        NextAttackTime = GetWorld()->GetTimeSeconds() + AttackCooldown;
        UGameplayStatics::ApplyDamage(Player, 8.0f, GetController(), this, UDamageType::StaticClass());
    }
}

float AAshArenaOpponent::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    Health = FMath::Max(0.0f, Health - AppliedDamage);
    StaggerTime = 0.28f;
    if (Health <= 0.0f)
    {
        SetActorEnableCollision(false);
        SetLifeSpan(1.0f);
    }
    return AppliedDamage;
}
