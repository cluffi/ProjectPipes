// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GlobalDefines.h"
#include "MainBlock/MainBlockDefines.h"
#include "LevelContentDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTPIPES_API ULevelContentDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<ELevelType, FLevelTypeAssetIds> AssetsForLevelType;
};
