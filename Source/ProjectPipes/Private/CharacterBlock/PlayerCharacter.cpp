#include "CharacterBlock/PlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "UObject/ConstructorHelpers.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Стартовые статы: FStats из GlobalDefines.h не имеет значений по умолчанию,
	// без этого CharacterSpeed = 0 и персонаж не сможет ходить.
	Stats.CharacterSpeed = 600.0;
	Stats.Hp = 100.0;
	Stats.MaxHp = 100.0;
	Stats.Level = 1.0;


	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->bOrientRotationToMovement = false; 
		Movement->RotationRate = FRotator(0.f, 540.f, 0.f);
	}

	// --- Camera boom (fixed isometric angle, does NOT rotate with the character) ---
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = TargetArmLength;
	SpringArm->SetRelativeRotation(FRotator(-50.f, -45.f, 0.f)); // угол наклона камеры
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll = false;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bDoCollisionTest = false;      // хз нужно ли это, но это чтобы камера через стены проходила, а не толкалась ими
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 10.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMesh->SetupAttachment(RootComponent);
	VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		VisualMesh->SetStaticMesh(CylinderMesh.Object);
	}
	// Размеры капсулы, можно менять
	VisualMesh->SetRelativeScale3D(FVector(0.68f, 0.68f, 1.76f));
	VisualMesh->SetRelativeLocation(FVector(0.f, 0.f, 0.f));

	// Настройки конуса
	AimIndicator = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AimIndicator"));
	AimIndicator->SetupAttachment(RootComponent);
	AimIndicator->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (ConeMesh.Succeeded())
	{
		AimIndicator->SetStaticMesh(ConeMesh.Object);
	}
	AimIndicator->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f));
	AimIndicator->SetRelativeLocation(FVector(55.f, 0.f, 20.f));
	AimIndicator->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));

	// Ассеты ввода грузим прямо здесь, чтобы класс работал и без Blueprint-наследника
	// (например когда GameMode спавнит именно C++ PlayerCharacter).
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> ImcFinder(TEXT("/Game/Input/IMC_Default.IMC_Default"));
	if (ImcFinder.Succeeded())
	{
		DefaultMappingContext = ImcFinder.Object;
	}
	static ConstructorHelpers::FObjectFinder<UInputAction> MoveFinder(TEXT("/Game/Input/IA_Move.IA_Move"));
	if (MoveFinder.Succeeded())
	{
		MoveAction = MoveFinder.Object;
	}
	static ConstructorHelpers::FObjectFinder<UInputAction> ZoomFinder(TEXT("/Game/Input/IA_Zoom.IA_Zoom"));
	if (ZoomFinder.Succeeded())
	{
		ZoomAction = ZoomFinder.Object;
	}
	static ConstructorHelpers::FObjectFinder<UInputAction> RotateFinder(TEXT("/Game/Input/IA_RotateCamera.IA_RotateCamera"));
	if (RotateFinder.Succeeded())
	{
		RotateCameraAction = RotateFinder.Object;
	}
	static ConstructorHelpers::FObjectFinder<UInputAction> RotateHoldFinder(TEXT("/Game/Input/IA_RotateCameraHold.IA_RotateCameraHold"));
	if (RotateHoldFinder.Succeeded())
	{
		RotateCameraHoldAction = RotateHoldFinder.Object;
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	SpringArm->TargetArmLength = TargetArmLength;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = static_cast<float>(Stats.CharacterSpeed);
	}
}

void APlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Плавный зум
	SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmLength, DeltaSeconds, ZoomInterpSpeed);


	if (!bRotatingCamera)
	{
		UpdateAim(DeltaSeconds);
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		}
		if (ZoomAction)
		{
			EIC->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Zoom);
		}
		if (RotateCameraAction)
		{
			EIC->BindAction(RotateCameraAction, ETriggerEvent::Triggered, this, &APlayerCharacter::RotateCamera);
		}
		if (RotateCameraHoldAction)
		{
			EIC->BindAction(RotateCameraHoldAction, ETriggerEvent::Started, this, &APlayerCharacter::StartRotateCamera);
			EIC->BindAction(RotateCameraHoldAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopRotateCamera);
			EIC->BindAction(RotateCameraHoldAction, ETriggerEvent::Canceled, this, &APlayerCharacter::StopRotateCamera);
		}
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LP = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* InputSys = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (DefaultMappingContext)
				{
					InputSys->AddMappingContext(DefaultMappingContext, 0);
				}
			}
		}
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Axis.IsNearlyZero())
	{
		return;
	}

	// Основа направления движения — собственное направление камеры, а НЕ направление прицеливания персонажа.
	// Поскольку у spring arm параметр bInheritYaw = false, камера использует
	// ОТНОСИТЕЛЬНЫЙ yaw рычага как свой мировой yaw, а вращение камеры с зажатой СКМ
	// изменяет именно это значение.
	// Поэтому управление WASD остаётся «относительным к экрану» и не смещается,
	// когда персонаж меняет направление прицеливания или когда камера вращается вокруг него.
	// Использование GetComponentRotation() ошибочно включало бы поворот прицеливания персонажа,
	// из-за чего управление движением и ощущалось сломанным.
	const float CameraYaw = SpringArm->GetRelativeRotation().Yaw;
	const FRotator YawRotation(0.f, CameraYaw, 0.f);

	const FVector Forward = YawRotation.RotateVector(FVector::ForwardVector);
	const FVector Right = YawRotation.RotateVector(FVector::RightVector);

	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
}

void APlayerCharacter::Zoom(const FInputActionValue& Value)
{
	const float Scroll = Value.Get<float>();
	TargetArmLength = FMath::Clamp(TargetArmLength - Scroll * ZoomStep, MinArmLength, MaxArmLength);
}

void APlayerCharacter::StartRotateCamera(const FInputActionValue& /*Value*/)
{
	bRotatingCamera = true;
}

void APlayerCharacter::StopRotateCamera(const FInputActionValue& /*Value*/)
{
	bRotatingCamera = false;
}

void APlayerCharacter::RotateCamera(const FInputActionValue& Value)
{
	if (!bRotatingCamera)
	{
		return;
	}

	const float MouseX = Value.Get<float>();
	SpringArm->AddRelativeRotation(FRotator(0.f, MouseX * CameraRotateSpeed, 0.f));
}

void APlayerCharacter::UpdateAim(float DeltaSeconds)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	FVector WorldOrigin, WorldDirection;
	if (!PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDirection))
	{
		return;
	}

	// Чтобы перс смотрел туда куда курсор показывает по плоскости
	const FVector CharLocation = GetActorLocation();
	const FPlane GroundPlane(FVector(0.f, 0.f, CharLocation.Z), FVector::UpVector);
	const FVector TraceEnd = WorldOrigin + WorldDirection * 100000.f;
	const FVector Target = FMath::LinePlaneIntersection(WorldOrigin, TraceEnd, GroundPlane);

	FVector ToTarget = Target - CharLocation;
	ToTarget.Z = 0.f;
	if (ToTarget.IsNearlyZero())
	{
		return;
	}

	FRotator Desired = ToTarget.Rotation();
	Desired.Pitch = 0.f;
	Desired.Roll = 0.f;

	const FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), Desired, DeltaSeconds, AimInterpSpeed);
	SetActorRotation(NewRotation);
}