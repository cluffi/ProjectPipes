// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainBlockDefines.generated.h"

USTRUCT(BlueprintType)
struct FLevelTypeAssetIds
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPrimaryAssetId> PrimaryDataAssets;
};
