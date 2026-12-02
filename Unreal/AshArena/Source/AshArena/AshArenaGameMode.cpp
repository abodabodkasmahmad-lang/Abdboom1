#include "AshFighterCharacter.h"
#include "AshArenaGameMode.h"
#include "UObject/ConstructorHelpers.h"

AAshArenaGameMode::AAshArenaGameMode()
{
    DefaultPawnClass = AAshFighterCharacter::StaticClass();
}
