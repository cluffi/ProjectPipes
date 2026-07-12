// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProceduralBlock/GenerationDataAsset.h"
#include "TownLevelContentPrimaryDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTPIPES_API UTownLevelContentPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UGenerationDataAsset* DistrictsDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UGenerationDataAsset* RoadsDataAsset;
};
