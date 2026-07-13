#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GlobalDefines.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class PROJECTPIPES_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// Геттер и сеттер для стат
	void SetStats(const FStats& NewStats) { Stats = NewStats; }
	FStats GetStats() const { return Stats; }

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Controller")
	TObjectPtr<APlayerController> PC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Camera")
	TObjectPtr<UCameraComponent> Camera;

	// Плейсхолдер, по сути капсула, заменить бы на игрока :)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Visual")
	TObjectPtr<UStaticMeshComponent> VisualMesh;

	// Конус указывающий на место куда целится перс
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Visual")
	TObjectPtr<UStaticMeshComponent> AimIndicator;

	// Ввод
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Input")
	TObjectPtr<UInputAction> ZoomAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Input")
	TObjectPtr<UInputAction> RotateCameraAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Input")
	TObjectPtr<UInputAction> RotateCameraHoldAction;

	// Настройки можно менять ниже
	UPROPERTY(EditAnywhere, Category = "Character Camera")
	float MinArmLength = 400.f;

	UPROPERTY(EditAnywhere, Category = "Character Camera")
	float MaxArmLength = 2500.f;

	UPROPERTY(EditAnywhere, Category = "Character Camera")
	float ZoomStep = 150.f;

	UPROPERTY(EditAnywhere, Category = "Character Camera")
	float ZoomInterpSpeed = 10.f;

	UPROPERTY(EditAnywhere, Category = "Character Camera")
	float CameraRotateSpeed = 1.f;

	UPROPERTY(EditAnywhere, Category = "Character Aim")
	float AimInterpSpeed = 15.f;

	virtual void BeginPlay() override;

private:
	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter", meta = (DisplayName = "Move"))
	void Move(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter", meta = (DisplayName = "Zoom"))
	void Zoom(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter", meta = (DisplayName = "Rotate Camera"))
	void RotateCamera(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter", meta = (DisplayName = "Start Rotate Camera"))
	void StartRotateCamera(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter", meta = (DisplayName = "Stop Rotate Camera"))
	void StopRotateCamera(const FInputActionValue& Value);

	void UpdateAim(float DeltaSeconds);

	float TargetArmLength = 1200.f;
	bool bRotatingCamera = false;

	UPROPERTY()
	FStats Stats;
};
