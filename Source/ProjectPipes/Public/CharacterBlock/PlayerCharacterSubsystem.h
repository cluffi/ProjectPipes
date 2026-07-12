#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "GlobalDefines.h"
#include "PlayerCharacterSubsystem.generated.h"

class APlayerCharacter;

// Публичный интерфейс блока Character.
// Остальные блоки (UI, генерация, ИИ и т. д.) взаимодействуют с персонажем ТОЛЬКО через эту подсистему,
// как из C++, так и из Blueprint.
UCLASS()
class PROJECTPIPES_API UPlayerCharacterSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Character")
	FStats GetStats() const;

	UFUNCTION(BlueprintCallable, Category = "Character")
	void SetStats(FStats NewStats);

private:
	// Персонаж — это pawn, которым сейчас управляет контроллер локального игрока.
	APlayerCharacter* ResolveCharacter() const;
};
