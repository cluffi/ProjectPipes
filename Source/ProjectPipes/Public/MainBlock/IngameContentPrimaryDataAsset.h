// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UIBlock/IngameUIDataAsset.h"
#include "MainBlock/LevelContentDataAsset.h"
#include "IngameContentPrimaryDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTPIPES_API UIngameContentPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UIngameUIDataAsset* IngameUI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ULevelContentDataAsset* LevelContentDataAsset;
};
