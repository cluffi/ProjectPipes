// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GlobalDefines.h"
#include "MainBlock/IngameContentPrimaryDataAsset.h"
#include "CustomGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	//Global DataAssets
	UPROPERTY(BlueprintType, BlueprintReadWrite)
	UIngameContentPrimaryDataAsset* IngameContentDataAsset;

	//Level generation
	UPROPERTY(BlueprintType, BlueprintReadWrite)
	TArray<FLevelTreeLayer> LevelTree;

	UPROPERTY(BlueprintType, BlueprintReadWrite)
	int32 CurrentLevelId;

	UPROPERTY(BlueprintType, BlueprintReadWrite)
	FGenerationParams GenerationParams;

	UPROPERTY(BlueprintType, BlueprintReadWrite)
	double LoadingTimeStart;

	UPROPERTY(BlueprintType, BlueprintReadWrite)
	double GenerationFrameTime;

	//UI
	UPROPERTY(BlueprintType, BlueprintReadWrite)
	FIngameUI IngameUI;
};
