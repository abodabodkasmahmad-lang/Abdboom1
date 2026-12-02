#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AshArenaEnvironment.generated.h"

UCLASS()
class ASHARENA_API AAshArenaEnvironment : public AActor
{
    GENERATED_BODY()
public:
    AAshArenaEnvironment();
protected:
    virtual void BeginPlay() override;
private:
    void AddBlock(const FVector& Location, const FVector& Size, const FRotator& Rotation, UStaticMesh* Mesh, const FLinearColor& Color);
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;
};
