// Fill out your copyright notice in the Description page of Project Settings.


#include "Blueprint/UserWidget.h"
#include "Engine/AssetManager.h"
#include "EngineUtils.h"
#include "Global/CustomGameInstance.h"
#include "MainBlock/IngameContentPrimaryDataAsset.h"
#include "MainBlock/LevelContentDataAsset.h"
#include "MainBlock/MainBlockBPLibrary.h"
#include "ProceduralBlock/GenerationPrimaryDataAsset.h"
#include "ProceduralBlock/ProceduralBlockBPLibrary.h"
#include "UIBlock/IngameUIDataAsset.h"
#include "UIBlock/LoadingScreen.h"
#include "UIBlock/ChangeLevel.h"


void UMainBlockBPLibrary::StartGame(UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}


	GameInstance->LevelTree = UProceduralBlockBPLibrary::GenerateLevelTree(10, 2, 3, 0, 2, 2);
	GameInstance->CurrentLevelId = 0;
	GameInstance->GenerationFrameTime = 0.0002;

	LoadIngameContentAssets(WorldContextObject);
	//FString Path = TEXT("UIngameContentDataAsset'/Game/UIBlock/Data/DataAssets/IngameUIDataAsset.IngameUIDataAsset'");
	//FSoftObjectPath IngameContentDataAsset(Path);
	//UIngameContentPrimaryDataAsset* LoadedIngameContentPrimaryDataAsset = Cast<UIngameContentPrimaryDataAsset>(IngameContentDataAsset.TryLoad());
	//if (!LoadedIngameContentPrimaryDataAsset)
	//{
	//	UE_LOG(LogTemp, Log, TEXT("Can't load asset: %s"), *Path);
	//	return;
	//}


	//UAssetManager* AssetManager = UAssetManager::GetIfInitialized();
	//if (!AssetManager->IsValid())
	//{
	//	UE_LOG(LogTemp, Log, TEXT("AssetManager is null"));
	//	return;
	//}

	//FPrimaryAssetId AssetId = FPrimaryAssetId(UGenerationPrimaryDataAsset::StaticClass()->GetFName(), TEXT("CityBaseMeshesDataAsset"));
	//
	//TArray<FPrimaryAssetId> AssetsToLoad {AssetId};

	//AssetManager->LoadPrimaryAssets(AssetsToLoad, TArray<FName>{TEXT("Town")}, FStreamableDelegate::CreateLambda(
	//	[WorldContextObject, AssetId]()
	//	{
	//		Postload(WorldContextObject);
	//	}));
}

void UMainBlockBPLibrary::LoadIngameContentAssets(UObject* WorldContextObject)
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	FPrimaryAssetId IngameContentAssetId = FPrimaryAssetId(FPrimaryAssetType(UIngameContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("IngameContentDataAsset")));
	AssetManager->LoadPrimaryAsset(IngameContentAssetId, TArray<FName>{}, FStreamableDelegate::CreateLambda(
		[IngameContentAssetId, WorldContextObject]()
		{
			UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

			if (!World)
			{
				UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
				return;
			}

			UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

			if (!GameInstance)
			{
				UE_LOG(LogTemp, Error, TEXT("UGameInstance is nullptr"));
				return;
			}
			
			GameInstance->IngameContentDataAsset = Cast<UIngameContentPrimaryDataAsset>(UAssetManager::GetIfInitialized()->GetPrimaryAssetObject(IngameContentAssetId));

			OnLoadIngameContentCompleted(WorldContextObject);
		}));

}

void UMainBlockBPLibrary::UnloadIngameContentAssets(UObject* WorldContextObject)
{
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	FPrimaryAssetId IngameContentAssetId = FPrimaryAssetId(FPrimaryAssetType(UIngameContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("IngameContentDataAsset")));
	AssetManager->UnloadPrimaryAsset(IngameContentAssetId);
}

void UMainBlockBPLibrary::OnLoadIngameContentCompleted(UObject* WorldContextObject)
{
	
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());
	
	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	OnLevelChanged(GameInstance->CurrentLevelId, WorldContextObject);
}

void UMainBlockBPLibrary::LoadLevelAssets(ELevelType LevelType, UObject* WorldContextObject)
{
	//DataAsset ELevelType - FPrimaryAssetId

	//UAssetManager* AssetManager = UAssetManager::GetIfInitialized();
	//if (!AssetManager->IsValid())
	//{
	//	UE_LOG(LogTemp, Log, TEXT("AssetManager is null"));
	//	return;
	//}
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	ULevelContentDataAsset* LevelContent = GameInstance->IngameContentDataAsset->LevelContentDataAsset;

	//FString Path = TEXT("ULevelContentDataAsset'/Game/MainBlock/Data/DataAssets/LevelContentDataAsset.LevelContentDataAsset'");
	//FSoftObjectPath LevelContentDataAsset(Path);
	//ULevelContentDataAsset* LevelContent = Cast<ULevelContentDataAsset>(LevelContentDataAsset.TryLoad());
	//if (!LevelContent)
	//{
	//	UE_LOG(LogTemp, Log, TEXT("Can't load asset: %s"), *Path);
	//	return;
	//}

	TArray<FPrimaryAssetId> AssetsToLoad;
	FLevelTypeAssetIds* AssetIds = LevelContent->AssetsForLevelType.Find(LevelType);
	if (!AssetIds)
	{
		UE_LOG(LogTemp, Log, TEXT("AssetId struct invalid"));
		return;
	}

	for (const FPrimaryAssetId& AssetId : AssetIds->PrimaryDataAssets)
	{
		AssetsToLoad.AddUnique(AssetId);
	}

	//switch (LevelType)
	//{
	//case ELevelType::Town:
	//	AssetsToLoad.Add(FPrimaryAssetId(UGenerationPrimaryDataAsset::StaticClass()->GetFName(), TEXT("CityBaseMeshesDataAsset")));
	//	break;
	//}

	AssetManager->LoadPrimaryAssets(AssetsToLoad, TArray<FName>{TEXT("Town")}, FStreamableDelegate::CreateLambda(
		[WorldContextObject, LevelType]()
		{
			Postload(LevelType, WorldContextObject);
		}));
}

void UMainBlockBPLibrary::UnloadLevelAssets(ELevelType LevelType, UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	ULevelContentDataAsset* LevelContent = GameInstance->IngameContentDataAsset->LevelContentDataAsset;

	//FString Path = TEXT("ULevelContentDataAsset'/Game/MainBlock/Data/DataAssets/LevelContentDataAsset.LevelContentDataAsset'");
	//FSoftObjectPath LevelContentDataAsset(Path);
	//ULevelContentDataAsset* LevelContent = Cast<ULevelContentDataAsset>(LevelContentDataAsset.TryLoad());
	//if (!LevelContent)
	//{
	//	UE_LOG(LogTemp, Log, TEXT("Can't load asset: %s"), *Path);
	//	return;
	//}

	TArray<FPrimaryAssetId> AssetsToUnLoad;
	FLevelTypeAssetIds* AssetIds = LevelContent->AssetsForLevelType.Find(LevelType);
	if (!AssetIds)
	{
		UE_LOG(LogTemp, Log, TEXT("AssetId struct invalid"));
		return;
	}

	for (const FPrimaryAssetId& AssetId : AssetIds->PrimaryDataAssets)
	{
		AssetsToUnLoad.AddUnique(AssetId);
	}

	AssetManager->UnloadPrimaryAssets(AssetsToUnLoad);
}

void UMainBlockBPLibrary::Postload(ELevelType LevelType, UObject* WorldContextObject)
{

	UE_LOG(LogTemp, Log, TEXT("PostLoad"));
	GenerateLevel(LevelType, WorldContextObject);
}

void UMainBlockBPLibrary::OnLevelEnded(UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	FLevelTreeNode* CurrentLevelNode = UProceduralBlockBPLibrary::GetNodeFromTreeById(GameInstance->LevelTree, GameInstance->CurrentLevelId);
	if (CurrentLevelNode)
	{
		if (CurrentLevelNode->Outputs.IsEmpty())
		{
			UE_LOG(LogTemp, Log, TEXT("Last level was ended"));
		}
		else
		{
			if (!GameInstance->IngameUI.ChangeLevel)
			{
				GameInstance->IngameUI.ChangeLevel = CreateWidget<UChangeLevel>(World, GameInstance->IngameContentDataAsset->IngameUI->ChangeLevelWidget);
			}

			GameInstance->IngameUI.ChangeLevel->AddToViewport();

			for (int32 Output : CurrentLevelNode->Outputs)
			{
				UE_LOG(LogTemp, Log, TEXT("%d "), Output);
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GetNodeFromTreeById return nullptr"));
		return;
	}

	//Show level change or endgame UI
	

	ClearLevel(WorldContextObject);
}

void UMainBlockBPLibrary::OnLevelChanged(int32 LevelId, UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}
	
	FLevelTreeNode* Level = UProceduralBlockBPLibrary::GetNodeFromTreeById(GameInstance->LevelTree, GameInstance->CurrentLevelId);

	if (!Level)
	{
		UE_LOG(LogTemp, Error, TEXT("GetNodeFromTreeById return nullptr"));
		return;
	}

	GameInstance->CurrentLevelId = LevelId;

	GameInstance->LoadingTimeStart = FPlatformTime::Seconds();

	if (!GameInstance->IngameUI.LoadingScreen)
	{
		GameInstance->IngameUI.LoadingScreen = CreateWidget<ULoadingScreen>(World, GameInstance->IngameContentDataAsset->IngameUI->LoadingScreenWidget);
	}
	GameInstance->IngameUI.LoadingScreen->AddToViewport();

	//LoadAssets
	LoadLevelAssets(Level->Type, WorldContextObject);
}

void UMainBlockBPLibrary::GenerateLevel(ELevelType LevelType, UObject* WorldContextObject)
{
	FGeneration GenerationStruct;

	switch (LevelType)
	{
	case ELevelType::Town:
		UProceduralBlockBPLibrary::GenerateTown(5, 3, 0, 0, FVector(1000.f, 1000.f, 0), 10, GenerationStruct, WorldContextObject);
		break;
	case ELevelType::BasicLevel:
		UProceduralBlockBPLibrary::GenerateTown(5, 4, 0, 0, FVector(1000.f, 1000.f, 0), 10, GenerationStruct, WorldContextObject);
		break;
	}

	TWeakObjectPtr<UWorld> World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
	if (!World.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("TWeakObjectPtr<UWorld> from GetWorldFromContextObjectChecked is invalid"));
		return;
	}

	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda(
		[GenerationStruct, World](float Delta)
		{
			bool bIsNotCompleted;

			if (!World.IsValid())
			{
				UE_LOG(LogTemp, Error, TEXT("TWeakObjectPtr<UWorld> from GetWorldFromContextObjectChecked is invalid"));
				return false;
			}
			bIsNotCompleted = UProceduralBlockBPLibrary::GenerateLocation(GenerationStruct, World);
			if (!bIsNotCompleted)
			{
				OnLevelGenerated(World.Get());
			}
			return bIsNotCompleted;
		}));

}

void UMainBlockBPLibrary::OnLevelGenerated(UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Level ready"));
	//Hide load scrin
	if (GameInstance->IngameUI.LoadingScreen)
	{
		UE_LOG(LogTemp, Log, TEXT("LoadingScreen not null"));
		GameInstance->IngameUI.LoadingScreen->OnAvaliableToRemove(FPlatformTime::Seconds() - GameInstance->LoadingTimeStart);
	}
	//Start level
}

void UMainBlockBPLibrary::ClearLevel(UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UWorld* from GetWorldFromContextObjectChecked is nullptr"));
		return;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return;
	}

	TArray<AActor*> ActorsToDelete;

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		ActorsToDelete.Add(*It);
	}

	for (int32 i = 0; i < ActorsToDelete.Num(); i++)
	{
		//UE_LOG(LogTemp, Log, TEXT("%s"), *ActorsToDelete[i]->GetName());
		//ActorsToDelete[i]->Destroy();
	}

	FLevelTreeNode* CurrentNode = UProceduralBlockBPLibrary::GetNodeFromTreeById(GameInstance->LevelTree, GameInstance->CurrentLevelId);
	
	if (!CurrentNode)
	{
		UE_LOG(LogTemp, Error, TEXT("GetNodeFromTreeById return nullptr"));
		return;
	}

	UnloadLevelAssets(CurrentNode->Type, WorldContextObject);

	if (!GEngine)
	{
		UE_LOG(LogTemp, Error, TEXT("GEngine* is nullptr"));
		return;
	}

	GEngine->ForceGarbageCollection(true);
}

void UMainBlockBPLibrary::OnGameEnded(bool bIsSuccesfully, UObject* WorldContextObject)
{
	UnloadIngameContentAssets(WorldContextObject);
}
