#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CityTrafficVehicle.generated.h"

UCLASS()
class CITYOPENWORLD_API ACityTrafficVehicle : public AActor
{
    GENERATED_BODY()

public:
    ACityTrafficVehicle();
    virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY(EditAnywhere, Category="Traffic") float CruiseSpeed = 600.0f;
    UPROPERTY(EditAnywhere, Category="Traffic", meta=(ClampMin=100.0)) float RouteLength = 8000.0f;
    UPROPERTY(EditAnywhere, Category="Traffic") bool bMoveForwardOnX = true;

private:
    FVector StartLocation;
};
