// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include <GlobalDefines.h>
#include "UISubsystem.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTPIPES_API UUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UISubsystem")
	FIngameUI IngameUI;

	UFUNCTION(BlueprintCallable, Category = "UISubsystem", meta = (DisplayName = "Add Change Level Widget"))
	void AddChangeLevelWidget();

	UFUNCTION(BlueprintCallable, Category = "UISubsystem", meta = (DisplayName = "Add Loading Screen Widget"))
	void AddLoadingScreenWidget();

	UFUNCTION(BlueprintCallable, Category = "UISubsystem", meta = (DisplayName = "Remove Loading Screen Widget"))
	void RemoveLoadingScreenWidget();
};
