// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GenerationPrimaryDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UGenerationPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AssetBundles = "Town"))
	TArray<UStaticMesh*> DistrictObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AssetBundles = "Town"))
	TArray<UStaticMesh*> Roads;
};
