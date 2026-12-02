#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CityOpenWorldCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class CITYOPENWORLD_API ACityOpenWorldCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ACityOpenWorldCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category = "Movement", meta = (ClampMin = "100.0"))
    float WalkSpeed = 420.0f;

    UPROPERTY(EditAnywhere, Category = "Movement", meta = (ClampMin = "100.0"))
    float SprintSpeed = 720.0f;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnAtRate(float Value);
    void LookUpAtRate(float Value);
    void StartSprint();
    void StopSprint();
};
