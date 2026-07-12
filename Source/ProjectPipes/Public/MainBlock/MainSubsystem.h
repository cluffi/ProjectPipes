// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MainSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UMainSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "Start Game"))
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "On Load Ingame Assets Completed"))
	void OnLoadIngameAssetsCompleted();

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "Postload"))
	void OnLoadLevelAssetsCompleted(ELevelType LevelType);

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "On Level Ended"))
	void OnLevelEnded();

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "On Level Changed"))
	void OnLevelChanged(int32 LevelId);

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "On Level Generated"))
	void OnLevelGenerated();

	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "Clear Level"))
	void ClearLevel();
	
	UFUNCTION(BlueprintCallable, Category = "MainSubsystem", meta = (DisplayName = "On Game Ended"))
	void OnGameEnded(bool bIsSuccessfully);
};
