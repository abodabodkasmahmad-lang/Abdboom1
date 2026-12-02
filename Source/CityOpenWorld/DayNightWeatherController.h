#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DayNightWeatherController.generated.h"

class UDirectionalLightComponent;
class USkyLightComponent;
class USkyAtmosphereComponent;
class UVolumetricCloudComponent;
class UExponentialHeightFogComponent;

UCLASS()
class CITYOPENWORLD_API ADayNightWeatherController : public AActor
{
    GENERATED_BODY()

public:
    ADayNightWeatherController();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UDirectionalLightComponent> Sun;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USkyLightComponent> Sky;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USkyAtmosphereComponent> Atmosphere;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UVolumetricCloudComponent> Clouds;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UExponentialHeightFogComponent> HeightFog;

    UPROPERTY(EditAnywhere, Category="World Time", meta=(ClampMin=0.0, ClampMax=24.0)) float TimeOfDay = 17.25f;
    UPROPERTY(EditAnywhere, Category="World Time", meta=(ClampMin=0.0)) float RealMinutesPerGameDay = 30.0f;
    UPROPERTY(EditAnywhere, Category="Weather", meta=(ClampMin=0.0, ClampMax=1.0)) float RainAmount = 0.0f;
    UPROPERTY(EditAnywhere, Category="Weather", meta=(ClampMin=0.0, ClampMax=1.0)) float CloudCoverage = 0.28f;
    UPROPERTY(EditAnywhere, Category="Weather") bool bAutoWeatherCycle = true;

private:
    float WeatherPhase = 0.0f;
};
