// Fill out your copyright notice in the Description page of Project Settings.


#include "MainBlock/MainSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "Engine/AssetManager.h"
#include "EngineUtils.h"
#include "Global/CustomGameInstance.h"
#include "MainBlock/IngameContentPrimaryDataAsset.h"
#include "MainBlock/LevelContentDataAsset.h"
#include "ProceduralBlock/GenerationPrimaryDataAsset.h"
#include "ProceduralBlock/ProceduralSubsystem.h"
#include "UIBlock/IngameUIDataAsset.h"
#include "UIBlock/LoadingScreen.h"
#include "UIBlock/ChangeLevel.h"
#include "GameFramework/Character.h"
#include "LoadBlock/LoadSubsystem.h"
#include "UIBlock/UISubsystem.h"

void UMainSubsystem::StartGame()
{
	UProceduralSubsystem* ProceduralSubsystem = GetGameInstance()->GetSubsystem<UProceduralSubsystem>();
	ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();
	
	ProceduralSubsystem->GenerateLevelTree(10, 2, 3, 0, 2, 2);
	ProceduralSubsystem->CurrentLevelId = 0;
	ProceduralSubsystem->GenerationFrameTime = 0.002;

	LoadSubsystem->LoadIngameAssets();
}

void UMainSubsystem::OnLoadIngameAssetsCompleted()
{
	OnLevelChanged(GetGameInstance()->GetSubsystem<UProceduralSubsystem>()->CurrentLevelId);
}

void UMainSubsystem::OnLoadLevelAssetsCompleted(ELevelType LevelType)
{
	UE_LOG(LogTemp, Log, TEXT("PostLoad"));
	GetGameInstance()->GetSubsystem<UProceduralSubsystem>()->GenerateLevel(LevelType);
}

void UMainSubsystem::OnLevelEnded()
{
	UProceduralSubsystem* ProceduralSubsystem = GetGameInstance()->GetSubsystem<UProceduralSubsystem>();
	UUISubsystem* UISubsystem = GetGameInstance()->GetSubsystem<UUISubsystem>();
	ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();

	FLevelTreeNode* CurrentLevelNode = ProceduralSubsystem->GetNodeFromTreeById(ProceduralSubsystem->CurrentLevelId);

	if (CurrentLevelNode)
	{
		if (CurrentLevelNode->Outputs.IsEmpty())
		{
			OnGameEnded(true);
			UE_LOG(LogTemp, Log, TEXT("Last level was ended"));
		}
		else
		{
			UISubsystem->AddChangeLevelWidget();
			//if (!UISubsystem->IngameUI.ChangeLevel)
			//{
			//	UISubsystem->IngameUI.ChangeLevel = CreateWidget<UChangeLevel>(LoadSubsystem->IngameContentDataAsset->IngameUI->ChangeLevelWidget);
			//}

			//UISubsystem->IngameUI.ChangeLevel->AddToViewport();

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
	

	ClearLevel();
}

void UMainSubsystem::OnLevelChanged(int32 LevelId)
{
	UProceduralSubsystem* ProceduralSubsystem = GetGameInstance()->GetSubsystem<UProceduralSubsystem>();
	UUISubsystem* UISubsystem = GetGameInstance()->GetSubsystem<UUISubsystem>();
	ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();
	ProceduralSubsystem->CurrentLevelId = LevelId;
	
	FLevelTreeNode* Level = ProceduralSubsystem->GetNodeFromTreeById(ProceduralSubsystem->CurrentLevelId);

	if (!Level)
	{
		UE_LOG(LogTemp, Error, TEXT("GetNodeFromTreeById return nullptr"));
		return;
	}

	UISubsystem->AddLoadingScreenWidget();
	//if (!UISubsystem->IngameUI.LoadingScreen)
	//{
	//	UISubsystem->IngameUI.LoadingScreen = CreateWidget<ULoadingScreen>(LoadSubsystem->IngameContentDataAsset->IngameUI->LoadingScreenWidget);
	//}
	//UISubsystem->IngameUI.LoadingScreen->AddToViewport();

	LoadSubsystem->LoadLevelAssets(Level->Type);

	ProceduralSubsystem->LoadingTimeStart = FPlatformTime::Seconds();
}

void UMainSubsystem::OnLevelGenerated()
{
	UUISubsystem* UISubsystem = GetGameInstance()->GetSubsystem<UUISubsystem>();

	UE_LOG(LogTemp, Log, TEXT("Level ready"));
	//Hide load screen
	UISubsystem->RemoveLoadingScreenWidget();

	//if (UISubsystem->IngameUI.LoadingScreen)
	//{
	//	UE_LOG(LogTemp, Log, TEXT("LoadingScreen not null"));
	//	UISubsystem->IngameUI.LoadingScreen->OnAvaliableToRemove(FPlatformTime::Seconds() - GetGameInstance()->GetSubsystem<UProceduralSubsystem>()->LoadingTimeStart);
	//}

	//Start level
}

void UMainSubsystem::ClearLevel()
{
	UProceduralSubsystem* ProceduralSubsystem = GetGameInstance()->GetSubsystem<UProceduralSubsystem>();
	ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();
	TArray<AActor*> ActorsToDelete;

	//for (TActorIterator<AActor> It(World); It; ++It)
	//{
	//	if (!(*It)->IsA(ACharacter::StaticClass()))
	//	{
	//		ActorsToDelete.Add(*It);
	//	}
	//}

	ActorsToDelete.Add(ProceduralSubsystem->GenerationParams.Domain);

	for (int32 i = 0; i < ActorsToDelete.Num(); i++)
	{
		if (ActorsToDelete[i])
		{
			UE_LOG(LogTemp, Log, TEXT("%s"), *ActorsToDelete[i]->GetName());
			ActorsToDelete[i]->Destroy();
		}
	}

	FLevelTreeNode* CurrentNode = ProceduralSubsystem->GetNodeFromTreeById(ProceduralSubsystem->CurrentLevelId);
	
	if (!CurrentNode)
	{
		UE_LOG(LogTemp, Error, TEXT("GetNodeFromTreeById return nullptr"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("CurrentNode: %s"), *UEnum::GetValueAsString(CurrentNode->Type));

	LoadSubsystem->UnloadLevelAssets(CurrentNode->Type);

	if (!GEngine)
	{
		UE_LOG(LogTemp, Error, TEXT("GEngine* is nullptr"));
		return;
	}

	GEngine->ForceGarbageCollection(true);
}

void UMainSubsystem::OnGameEnded(bool bIsSuccesfully)
{
	GetGameInstance()->GetSubsystem<ULoadSubsystem>()->UnloadIngameAssets();
}
