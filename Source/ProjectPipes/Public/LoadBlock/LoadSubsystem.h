// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LoadSubsystem.generated.h"

/**
 * 
 */
class UIngameContentPrimaryDataAsset;

UCLASS()
class PROJECTPIPES_API ULoadSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LoadSubsystem")
	UIngameContentPrimaryDataAsset* IngameContentDataAsset;

	UFUNCTION(BlueprintCallable, Category = "LoadSubsystem", meta = (DisplayName = "Load Ingame Assets"))
	void LoadIngameAssets();

	UFUNCTION(BlueprintCallable, Category = "LoadSubsystem", meta = (DisplayName = "Unload Ingame Assets"))
	void UnloadIngameAssets();

	UFUNCTION(BlueprintCallable, Category = "LoadSubsystem", meta = (DisplayName = "Load Level Assets"))
	void LoadLevelAssets(ELevelType LevelType);

	UFUNCTION(BlueprintCallable, Category = "LoadSubsystem", meta = (DisplayName = "Unload Level Assets"))
	void UnloadLevelAssets(ELevelType LevelType);
};
