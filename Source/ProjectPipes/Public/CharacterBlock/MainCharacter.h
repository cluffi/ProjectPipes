// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MainCharacter.generated.h"


class UInputAction;
class USpringArmComponent;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class PROJECTPIPES_API AMainCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMainCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	virtual void Tick(float DeltaTime) override;

protected:

	// ================= COMPONENTS =================

	// ================= INPUT =================

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ZoomAction;


	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* StartAction;

	UPROPERTY(Transient)
	USpringArmComponent* CameraBoom;

	// ================= STATE =================

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State", meta = (AllowPrivateAccess = "true"))
	bool bControlsEnabled = false;

	// ================= INPUT FUNCTIONS =================

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	// ==== ZOOM SETTINGS ====

	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float MinZoom = 200.f;

	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float MaxZoom = 16000.f;

	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float ZoomSpeed = 100.f;

	void Zoom(const FInputActionValue& Value);

public:

	UFUNCTION(BlueprintCallable, Category = "State")
	void StartGameplay();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoMove(float Right, float Forward);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoLook(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoJumpStart();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoJumpEnd();


public:


};
