// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MainBlockBPLibrary.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UMainBlockBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Start Game", WorldContext = "WorldContextObject"))
	static void StartGame(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Load Ingame Content Assets", WorldContext = "WorldContextObject"))
	static void LoadIngameContentAssets(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Unload Ingame Content Assets", WorldContext = "WorldContextObject"))
	static void UnloadIngameContentAssets(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Unload Ingame Content Assets", WorldContext = "WorldContextObject"))
	static void OnLoadIngameContentCompleted(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Load Level Assets", WorldContext = "WorldContextObject"))
	static void LoadLevelAssets(ELevelType LevelType, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Unload Level Assets", WorldContext = "WorldContextObject"))
	static void UnloadLevelAssets(ELevelType LevelType, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Postload", WorldContext = "WorldContextObject"))
	static void Postload(ELevelType LevelType, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "On Level Ended", WorldContext = "WorldContextObject"))
	static void OnLevelEnded(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "On Level Changed", WorldContext = "WorldContextObject"))
	static void OnLevelChanged(int32 LevelId, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Generate Level", WorldContext = "WorldContextObject"))
	static void GenerateLevel(ELevelType LevelType, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Generate Level", WorldContext = "WorldContextObject"))
	static void OnLevelGenerated(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "Clear Level", WorldContext = "WorldContextObject"))
	static void ClearLevel(UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category = "MainBlock", meta = (DisplayName = "On Game Ended", WorldContext = "WorldContextObject"))
	static void OnGameEnded(bool bIsSuccessfully, UObject* WorldContextObject);
};
