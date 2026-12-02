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
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category="Movement", meta=(ClampMin="100.0"))
    float WalkSpeed = 420.0f;
    UPROPERTY(EditAnywhere, Category="Movement", meta=(ClampMin="100.0"))
    float SprintSpeed = 720.0f;

    UPROPERTY(EditAnywhere, Category="Cinematic Camera", meta=(ClampMin="50.0", ClampMax="110.0"))
    float WalkFOV = 78.0f;
    UPROPERTY(EditAnywhere, Category="Cinematic Camera", meta=(ClampMin="50.0", ClampMax="120.0"))
    float SprintFOV = 84.0f;
    UPROPERTY(EditAnywhere, Category="Cinematic Camera", meta=(ClampMin="0.1"))
    float CameraBlendSpeed = 4.0f;

    bool bIsSprinting = false;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnAtRate(float Value);
    void LookUpAtRate(float Value);
    void StartSprint();
    void StopSprint();
};
