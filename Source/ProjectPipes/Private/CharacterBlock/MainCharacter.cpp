#include "CharacterBlock/MainCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

#include "Engine/LocalPlayer.h"

// ================= CONSTRUCTOR =================

AMainCharacter::AMainCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Character should not rotate with controller
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Movement settings
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);

	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
}
// ================= BEGIN PLAY =================

void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Find SpringArm created in Blueprint
	CameraBoom = FindComponentByClass<USpringArmComponent>();
	if (!CameraBoom)
	{
		UE_LOG(LogTemp, Error, TEXT("ASG_Character: CameraBoom (SpringArm) not found on %s"), *GetName());
	}

	// Add Mapping Context (Enhanced Input)
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (DefaultMappingContext)
				{
					Subsystem->AddMappingContext(DefaultMappingContext, 0);
				}
			}
		}
	}

	// Freeze controls at spawn (loading emulation)
	bControlsEnabled = false;

	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		PC->SetIgnoreMoveInput(true);
		PC->SetIgnoreLookInput(true);
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->DisableMovement();
	}
}


// ================= TICK =================

void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// ================= INPUT BINDING =================

void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent =
		Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(
				MoveAction,
				ETriggerEvent::Triggered,
				this,
				&AMainCharacter::Move
			);
		}

		if (LookAction)
		{
			EnhancedInputComponent->BindAction(
				LookAction,
				ETriggerEvent::Triggered,
				this,
				&AMainCharacter::Look
			);
		}

		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(
				JumpAction,
				ETriggerEvent::Started,
				this,
				&AMainCharacter::DoJumpStart
			);

			EnhancedInputComponent->BindAction(
				JumpAction,
				ETriggerEvent::Completed,
				this,
				&AMainCharacter::DoJumpEnd
			);
		}

		if (ZoomAction)
		{
			EnhancedInputComponent->BindAction(
				ZoomAction,
				ETriggerEvent::Triggered,
				this,
				&AMainCharacter::Zoom
			);
		}

		if (StartAction)
		{
			EnhancedInputComponent->BindAction(
				StartAction,
				ETriggerEvent::Started,
				this,
				&AMainCharacter::StartGameplay
			);
		}
	}

}

// ================= MOVE =================

void AMainCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	DoMove(MovementVector.X, MovementVector.Y);
}

void AMainCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AMainCharacter::DoMove(float Right, float Forward)
{
	if (Controller == nullptr)
		return;

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, Forward);
	AddMovementInput(RightDirection, Right);
}

void AMainCharacter::DoLook(float Yaw, float Pitch)
{


	if (Controller == nullptr)
		return;

	AddControllerYawInput(Yaw);
	AddControllerPitchInput(Pitch);
}

void AMainCharacter::DoJumpStart()
{
	Jump();
}

void AMainCharacter::DoJumpEnd()
{
	StopJumping();
}

void AMainCharacter::Zoom(const FInputActionValue& Value)
{
	float ZoomValue = Value.Get<float>();

	if (!CameraBoom)
		return;

	float NewLength = CameraBoom->TargetArmLength - (ZoomValue * ZoomSpeed);

	NewLength = FMath::Clamp(NewLength, MinZoom, MaxZoom);

	CameraBoom->TargetArmLength = NewLength;
}

void AMainCharacter::StartGameplay()
{
	if (bControlsEnabled)
		return;

	bControlsEnabled = true;

	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		PC->SetIgnoreMoveInput(false);
		PC->SetIgnoreLookInput(false);
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetMovementMode(MOVE_Walking);
	}
}


