#include "AshArenaGameMode.h"
#include "AshArenaEnvironment.h"
#include "AshArenaOpponent.h"
#include "AshFighterCharacter.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AAshArenaGameMode::AAshArenaGameMode()
{
    DefaultPawnClass = AAshFighterCharacter::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

void AAshArenaGameMode::StartPlay()
{
    UWorld* World = GetWorld();
    if (World)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<AAshArenaEnvironment>(AAshArenaEnvironment::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
        World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0.0f, 500.0f, 105.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<AAshArenaOpponent>(AAshArenaOpponent::StaticClass(), FVector(0.0f, -500.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f), Params);
    }
    Super::StartPlay();
}
