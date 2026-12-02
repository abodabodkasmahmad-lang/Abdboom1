#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralPedestrian.generated.h"

UCLASS()
class CITYOPENWORLD_API AProceduralPedestrian : public AActor
{
    GENERATED_BODY()

public:
    AProceduralPedestrian();
    virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCapsuleComponent> Capsule;
    UPROPERTY(EditAnywhere, Category="Pedestrian", meta=(ClampMin=20.0)) float WalkSpeed = 85.0f;
    UPROPERTY(EditAnywhere, Category="Pedestrian", meta=(ClampMin=100.0)) float WanderingRadius = 700.0f;

private:
    FVector Origin;
    float Heading = 0.0f;
    float DecisionTimer = 0.0f;
};
