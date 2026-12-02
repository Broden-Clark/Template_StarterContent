// Fill out your copyright notice in the Description page of Project Settings.


#include "GameOverW.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UGameOverW::NativeConstruct()
{
	if (PlayAgain)
	{
		PlayAgain->OnClicked.AddDynamic(this, &UGameOverW::PlayAgainOnClicked);
	}

	if (QuitGame)
	{
		QuitGame->OnClicked.AddDynamic(this, &UGameOverW::QuitGameOnClicked);
	}

	FInputModeUIOnly UIOnly;
	GetOwningPlayer()->SetInputMode(UIOnly);
	GetOwningPlayer()->bShowMouseCursor = true;
}

void UGameOverW::PlayAgainOnClicked()
{
	UGameplayStatics::OpenLevel(this, "Main");

	FInputModeGameOnly GameOnly;
	GetOwningPlayer()->SetInputMode(GameOnly);
}

void UGameOverW::QuitGameOnClicked()
{
	TEnumAsByte<EQuitPreference::Type> QuitPreference = EQuitPreference::Quit;
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), QuitPreference, true);
}
