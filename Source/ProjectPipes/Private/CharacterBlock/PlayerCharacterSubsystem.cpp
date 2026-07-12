#include "CharacterBlock/PlayerCharacterSubsystem.h"

#include "CharacterBlock/PlayerCharacter.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

APlayerCharacter* UPlayerCharacterSubsystem::ResolveCharacter() const
{
	const ULocalPlayer* LP = GetLocalPlayer<ULocalPlayer>();
	APlayerController* PC = LP ? LP->GetPlayerController(LP->GetWorld()) : nullptr;
	return PC ? Cast<APlayerCharacter>(PC->GetPawn()) : nullptr;
}

FStats UPlayerCharacterSubsystem::GetStats() const
{
	const APlayerCharacter* Character = ResolveCharacter();
	return Character ? Character->GetStats() : FStats();
}

void UPlayerCharacterSubsystem::SetStats(FStats NewStats)
{
	if (APlayerCharacter* Character = ResolveCharacter())
	{
		Character->SetStats(NewStats);
	}
}
