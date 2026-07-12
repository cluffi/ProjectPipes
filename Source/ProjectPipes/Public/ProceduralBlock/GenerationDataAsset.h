// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProceduralBlockDefines.h"
#include "GenerationDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTPIPES_API UGenerationDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGeneration> GenerationChunks;
};
