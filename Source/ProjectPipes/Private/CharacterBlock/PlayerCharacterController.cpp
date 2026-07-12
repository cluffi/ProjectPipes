#include "CharacterBlock/PlayerCharacterController.h"

void APlayerCharacterController::BeginPlay()
{
	Super::BeginPlay();

	bShowMouseCursor = true; //Видимость курсора
	SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
}
