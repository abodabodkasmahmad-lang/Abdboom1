#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralStreetActor.generated.h"

UCLASS()
class CITYOPENWORLD_API AProceduralStreetActor : public AActor
{
    GENERATED_BODY()

public:
    AProceduralStreetActor();

protected:
    UPROPERTY(EditAnywhere, Category="Street") FVector GridSize = FVector(4200.0f, 4200.0f, 1.0f);
    UPROPERTY(EditAnywhere, Category="Street", meta=(ClampMin=400.0)) float BlockDistance = 900.0f;
    UPROPERTY(EditAnywhere, Category="Street", meta=(ClampMin=80.0)) float RoadWidth = 260.0f;
    UPROPERTY(EditAnywhere, Category="Street", meta=(ClampMin=1)) int32 BlockSeed = 48271;

    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY() TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> RoadMeshes;

    void ClearGeneratedMeshes();
    float StableNoise(int32 X, int32 Y) const;
};
