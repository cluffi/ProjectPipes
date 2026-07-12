// Fill out your copyright notice in the Description page of Project Settings.


#include "LoadBlock/LoadSubsystem.h"
#include "Engine/AssetManager.h"
#include "MainBlock/IngameContentPrimaryDataAsset.h"
#include "MainBlock/MainSubsystem.h"

void ULoadSubsystem::LoadIngameAssets()
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	FPrimaryAssetId IngameContentAssetId = FPrimaryAssetId(FPrimaryAssetType(UIngameContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("IngameContentDataAsset")));
	AssetManager->LoadPrimaryAsset(IngameContentAssetId, TArray<FName>{}, FStreamableDelegate::CreateLambda(
		[IngameContentAssetId, this]()
		{
			IngameContentDataAsset = Cast<UIngameContentPrimaryDataAsset>(UAssetManager::GetIfInitialized()->GetPrimaryAssetObject(IngameContentAssetId));

			GetGameInstance()->GetSubsystem<UMainSubsystem>()->OnLoadIngameAssetsCompleted();
		}));

}

void ULoadSubsystem::UnloadIngameAssets()
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	FPrimaryAssetId IngameContentAssetId = FPrimaryAssetId(FPrimaryAssetType(UIngameContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("IngameContentDataAsset")));
	AssetManager->UnloadPrimaryAsset(IngameContentAssetId);
}

void ULoadSubsystem::LoadLevelAssets(ELevelType LevelType)
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	ULevelContentDataAsset* LevelContent = IngameContentDataAsset->LevelContentDataAsset;

	TArray<FPrimaryAssetId> AssetsToLoad;
	FLevelTypeAssetIds* AssetIds = LevelContent->AssetsForLevelType.Find(LevelType);

	UE_LOG(LogTemp, Log, TEXT("CurrentNode: %s"), *UEnum::GetValueAsString(LevelType));

	if (!AssetIds)
	{
		UE_LOG(LogTemp, Warning, TEXT("PrimaryDataAssetIds for current biome not found in ULevelContentDataAsset"));
		return;
	}

	for (const FPrimaryAssetId& AssetId : AssetIds->PrimaryDataAssets)
	{
		AssetsToLoad.AddUnique(AssetId);
		UE_LOG(LogTemp, Log, TEXT("AssetId: %s"), *AssetId.PrimaryAssetName.ToString());
	}

	AssetManager->LoadPrimaryAssets(AssetsToLoad, TArray<FName>{}, FStreamableDelegate::CreateLambda(
		[LevelType, this]()
		{
			GetGameInstance()->GetSubsystem<UMainSubsystem>()->OnLoadLevelAssetsCompleted(LevelType);
		}));
}

void ULoadSubsystem::UnloadLevelAssets(ELevelType LevelType)
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	ULevelContentDataAsset* LevelContent = IngameContentDataAsset->LevelContentDataAsset;

	TArray<FPrimaryAssetId> AssetsToUnLoad;
	FLevelTypeAssetIds* AssetIds = LevelContent->AssetsForLevelType.Find(LevelType);

	if (!AssetIds)
	{
		UE_LOG(LogTemp, Warning, TEXT("AssetId struct is invalid"));
		return;
	}

	for (const FPrimaryAssetId& AssetId : AssetIds->PrimaryDataAssets)
	{
		AssetsToUnLoad.AddUnique(AssetId);
	}

	AssetManager->UnloadPrimaryAssets(AssetsToUnLoad);
}