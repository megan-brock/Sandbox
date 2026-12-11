#include "SandboxPlayerCharacter.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"

void ASandboxPlayerCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
}

void ASandboxPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASandboxPlayerCharacter::Move);
		EnhancedInputComponent->BindAction(TurnAction, ETriggerEvent::Triggered, this, &ASandboxPlayerCharacter::Turn);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASandboxPlayerCharacter::Look);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

ASandboxPlayerCharacter::ASandboxPlayerCharacter()
{
	bUseControllerRotationYaw = true;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

void ASandboxPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ASandboxPlayerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	
	if (Controller && CharacterControlComponent && MovementVector.SquaredLength() > 0.1f)
	{
		// 1. Smoothly align body yaw with head yaw when moving
		auto HeadRotation = CharacterControlComponent->HeadRotationTarget;
		if (!FMath::IsNearlyZero(HeadRotation.Yaw, 0.1f))
		{
			const float DeltaTime = GetWorld()->GetDeltaSeconds();
			const float NewHeadYaw = FMath::FInterpTo(HeadRotation.Yaw, 0.0f, DeltaTime, 8.0f);
			const float YawStep = HeadRotation.Yaw - NewHeadYaw;
	
			FRotator NewControlRot = Controller->GetControlRotation();
			NewControlRot.Yaw = FRotator::NormalizeAxis(NewControlRot.Yaw + YawStep);
			Controller->SetControlRotation(NewControlRot);
	
			HeadRotation.Yaw = NewHeadYaw;
			
			CharacterControlComponent->HeadRotationTarget = HeadRotation;
		}
	
		// 2. Move relative to the updated facing direction
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void ASandboxPlayerCharacter::Turn(const FInputActionValue& Value)
{
	// float RotationVector = Value.Get<float>();
	//
	// if (Controller)
	// {
	// 	AddControllerYawInput(RotationVector);
	// }
}

void ASandboxPlayerCharacter::Look(const FInputActionValue& Value)
{
	FVector2D Value2D = Value.Get<FVector2D>();
	
	FRotator HeadRotation = CharacterControlComponent->HeadRotationTarget;
	HeadRotation.Roll = FMath::Clamp(HeadRotation.Roll + Value2D.Y, -90.0f, 70.0f);
	HeadRotation.Pitch = 0.0f;
	HeadRotation.Yaw = FMath::Clamp(HeadRotation.Yaw + Value2D.X, -90.0f, 90.0f);
	
	CharacterControlComponent->HeadRotationTarget = HeadRotation;
}
