#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AshArenaGameMode.generated.h"

UCLASS()
class ASHARENA_API AAshArenaGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AAshArenaGameMode();
    virtual void StartPlay() override;
};
