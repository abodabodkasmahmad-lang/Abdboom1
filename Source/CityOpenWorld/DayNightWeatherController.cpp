#include "DayNightWeatherController.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Kismet/KismetMathLibrary.h"

ADayNightWeatherController::ADayNightWeatherController()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    Sun->SetupAttachment(SceneRoot);
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetLightUnits(ELightUnits::Lux);
    Sun->SetIntensity(120000.0f);
    Sun->SetCastShadows(true);

    Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    Sky->SetupAttachment(SceneRoot);
    Sky->SetMobility(EComponentMobility::Movable);
    Sky->bRealTimeCapture = true;

    Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
    Atmosphere->SetupAttachment(SceneRoot);

    Clouds = CreateDefaultSubobject<UVolumetricCloudComponent>(TEXT("VolumetricClouds"));
    Clouds->SetupAttachment(SceneRoot);

    HeightFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("HeightFog"));
    HeightFog->SetupAttachment(SceneRoot);
    HeightFog->SetDensity(0.018f);
}

void ADayNightWeatherController::BeginPlay()
{
    Super::BeginPlay();
}

void ADayNightWeatherController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (RealMinutesPerGameDay > 0.0f)
    {
        TimeOfDay += DeltaTime * (24.0f / (RealMinutesPerGameDay * 60.0f));
        if (TimeOfDay >= 24.0f) TimeOfDay -= 24.0f;
    }

    const float SunAngle = FMath::Max(0.0f, FMath::Cos((TimeOfDay - 12.0f) * PI / 12.0f));
    const float DayMix = FMath::SmoothStep(0.0f, 0.38f, SunAngle);

    FRotator SunRotation;
    SunRotation.Pitch = FMath::Lerp(-86.0f, 86.0f, TimeOfDay / 24.0f);
    SunRotation.Yaw = 28.0f + TimeOfDay * 12.0f;
    Sun->SetWorldRotation(SunRotation);
    Sun->SetIntensity(FMath::Lerp(0.0f, 120000.0f, DayMix));

    FLinearColor Sunset = FLinearColor(1.0f, 0.32f, 0.12f);
    FLinearColor Noon = FLinearColor(1.0f, 0.88f, 0.72f);
    FLinearColor Night = FLinearColor(0.035f, 0.07f, 0.16f);
    const float SunsetMix = FMath::Clamp(1.0f - FMath::Abs(SunAngle - 0.18f) * 5.5f, 0.0f, 1.0f);
    FLinearColor SunColor = FMath::Lerp(Night, FMath::Lerp(Noon, Sunset, SunsetMix), DayMix);
    Sun->SetLightColor(SunColor);

    Sky->SetIntensity(FMath::Lerp(0.08f, 1.15f, DayMix));
    Sky->SetLightColor(FMath::Lerp(Night, FLinearColor(0.67f, 0.82f, 1.0f), DayMix));

    if (bAutoWeatherCycle)
    {
        WeatherPhase += DeltaTime * 0.003f;
        CloudCoverage = FMath::Clamp(0.28f + FMath::Sin(WeatherPhase) * 0.16f, 0.05f, 0.72f);
        RainAmount = FMath::Max(0.0f, FMath::Sin(WeatherPhase - 1.3f) - 0.72f) * 3.2f;
    }

    HeightFog->SetDensity(FMath::Lerp(0.018f, 0.065f, RainAmount));
    HeightFog->SetFogInscatteringColor(FMath::Lerp(FLinearColor(0.25f, 0.32f, 0.38f), FLinearColor(0.16f, 0.19f, 0.21f), RainAmount));

    // These values create a cinematic but balanced default. Visual quality still depends on the map assets and hardware.
    Sun->SetTemperature(FMath::Lerp(18000.0f, 6500.0f, DayMix));
}
