// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHUD.h"
#include "Components/TextBlock.h"

void UPlayerHUD::ShowStats(int32 Score, int32 Wave)
{
	if (!GameStats)
	{
		return;
	}

	const auto StatsText = FText::Format(
		NSLOCTEXT("FPSurvival", "PlayerStats", "Score: {0}\nWave: {1}"),
		FText::AsNumber(Score),
		FText::AsNumber(Wave));
	GameStats->SetText(StatsText);
}

void UPlayerHUD::ChangeText(const FText& NewText)
{
	if (!InteractText)
	{
		return;
	}

	InteractText->SetText(NewText);
}
