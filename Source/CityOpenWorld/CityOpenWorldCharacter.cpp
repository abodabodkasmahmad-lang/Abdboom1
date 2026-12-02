#include "CityOpenWorldCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"

ACityOpenWorldCharacter::ACityOpenWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    Movement->JumpZVelocity = 520.0f;
    Movement->AirControl = 0.32f;
    Movement->MaxWalkSpeed = WalkSpeed;
    Movement->BrakingDecelerationWalking = 1800.0f;
    Movement->MaxAcceleration = 1800.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 48.0f, 58.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 9.0f;
    CameraBoom->bEnableCameraRotationLag = true;
    CameraBoom->CameraRotationLagSpeed = 12.0f;
    CameraBoom->bDoCollisionTest = true;
    CameraBoom->ProbeSize = 14.0f;
    CameraBoom->ProbeChannel = ECC_Camera;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->SetFieldOfView(WalkFOV);

    // Subtle post-process treatment: restrained vignette and film grain, not a substitute for assets or lighting.
    FPostProcessSettings& Post = FollowCamera->PostProcessSettings;
    Post.bOverride_VignetteIntensity = true;
    Post.VignetteIntensity = 0.22f;
    Post.bOverride_FilmGrainIntensity = true;
    Post.FilmGrainIntensity = 0.12f;
    Post.bOverride_SceneFringeIntensity = true;
    Post.SceneFringeIntensity = 0.15f;
    Post.bOverride_BloomIntensity = true;
    Post.BloomIntensity = 0.25f;
    FollowCamera->PostProcessBlendWeight = 1.0f;
}

void ACityOpenWorldCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float TargetFOV = bIsSprinting ? SprintFOV : WalkFOV;
    const float NewFOV = FMath::FInterpTo(FollowCamera->FieldOfView, TargetFOV, DeltaSeconds, CameraBlendSpeed);
    FollowCamera->SetFieldOfView(NewFOV);

    // Slightly widen the follow distance during a sprint for a more readable action frame.
    const float TargetArmLength = bIsSprinting ? 390.0f : 360.0f;
    CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetArmLength, DeltaSeconds, 3.0f);
}

void ACityOpenWorldCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ACityOpenWorldCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ACityOpenWorldCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAxis(TEXT("TurnRate"), this, &ACityOpenWorldCharacter::TurnAtRate);
    PlayerInputComponent->BindAxis(TEXT("LookUpRate"), this, &ACityOpenWorldCharacter::LookUpAtRate);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ACityOpenWorldCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ACityOpenWorldCharacter::StopSprint);
}

void ACityOpenWorldCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void ACityOpenWorldCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void ACityOpenWorldCharacter::TurnAtRate(float Value)
{
    AddControllerYawInput(Value * 45.0f * GetWorld()->GetDeltaSeconds());
}

void ACityOpenWorldCharacter::LookUpAtRate(float Value)
{
    AddControllerPitchInput(Value * 45.0f * GetWorld()->GetDeltaSeconds());
}

void ACityOpenWorldCharacter::StartSprint()
{
    bIsSprinting = true;
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ACityOpenWorldCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
