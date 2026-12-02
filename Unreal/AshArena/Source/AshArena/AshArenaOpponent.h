#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AshArenaOpponent.generated.h"

UCLASS()
class ASHARENA_API AAshArenaOpponent : public ACharacter
{
    GENERATED_BODY()
public:
    AAshArenaOpponent();
    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY()
    TObjectPtr<class UStaticMeshComponent> Torso;
    UPROPERTY()
    TObjectPtr<class UStaticMeshComponent> Head;
    float Health = 100.0f;
    float AttackCooldown = 1.5f;
    float NextAttackTime = 0.0f;
    float StaggerTime = 0.0f;
};
