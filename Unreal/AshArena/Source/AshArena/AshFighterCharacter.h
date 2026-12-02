#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AshFighterCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ASHARENA_API AAshFighterCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAshFighterCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Attack();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Combat", meta=(ClampMin="50.0", ClampMax="500.0"))
    float AttackRange = 190.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat", meta=(ClampMin="1.0", ClampMax="100.0"))
    float AttackDamage = 15.0f;
};
