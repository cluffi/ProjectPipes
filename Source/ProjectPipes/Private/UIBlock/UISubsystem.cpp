// Fill out your copyright notice in the Description page of Project Settings.


#include "UIBlock/UISubsystem.h"
#include "UIBlock/ChangeLevel.h"
#include "UIBlock/LoadingScreen.h"
#include "ProceduralBlock/ProceduralSubsystem.h"
#include "LoadBlock/LoadSubsystem.h"
#include "MainBlock/IngameContentPrimaryDataAsset.h"
#include "UIBlock/IngameUIDataAsset.h"

void UUISubsystem::AddChangeLevelWidget()
{
	if (!IngameUI.ChangeLevel)
	{
		ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();
		IngameUI.ChangeLevel = CreateWidget<UChangeLevel>(GetWorld(), LoadSubsystem->IngameContentDataAsset->IngameUI->ChangeLevelWidget);
	}

	IngameUI.ChangeLevel->AddToViewport();
}

void UUISubsystem::AddLoadingScreenWidget()
{
	if (!IngameUI.LoadingScreen)
	{
		ULoadSubsystem* LoadSubsystem = GetGameInstance()->GetSubsystem<ULoadSubsystem>();
		IngameUI.LoadingScreen = CreateWidget<ULoadingScreen>(GetWorld(), LoadSubsystem->IngameContentDataAsset->IngameUI->LoadingScreenWidget);
	}

	IngameUI.LoadingScreen->AddToViewport();
}

void UUISubsystem::RemoveLoadingScreenWidget()
{
	if (IngameUI.LoadingScreen)
	{
		UProceduralSubsystem* ProceduralSubsystem = GetGameInstance()->GetSubsystem<UProceduralSubsystem>();
		IngameUI.LoadingScreen->OnAvaliableToRemove(FPlatformTime::Seconds() - ProceduralSubsystem->LoadingTimeStart);
	}
}