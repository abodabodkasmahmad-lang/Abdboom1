#include "CityOpenWorldGameMode.h"
#include "CityOpenWorldCharacter.h"

ACityOpenWorldGameMode::ACityOpenWorldGameMode()
{
    DefaultPawnClass = ACityOpenWorldCharacter::StaticClass();
}
