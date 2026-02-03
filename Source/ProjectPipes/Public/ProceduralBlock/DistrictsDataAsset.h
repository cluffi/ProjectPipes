// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProceduralBlockDefines.h"
#include "DistrictsDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UDistrictsDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FDistrict> Districts;
};
