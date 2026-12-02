// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSurvivalGameMode.h"
#include "Enemy.h"
#include "EngineUtils.h"
#include "FPSurvivalCharacter.h"
#include "GameFramework/PlayerController.h"
#include "NavigationSystem.h"
#include "TimerManager.h"

AFPSurvivalGameMode::AFPSurvivalGameMode()
{
	// stub
}

void AFPSurvivalGameMode::BeginPlay()
{
	Super::BeginPlay();

	NavigationSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);

	const auto* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		PlayerCharacter = Cast<AFPSurvivalCharacter>(PlayerController->GetCharacter());
	}

	if (PlayerCharacter)
	{
		PlayerCharacter->UpdateHUD(Score, WaveNumber);
	}

	if (!Enemy)
	{
		return;
	}

	StartWave();
}

void AFPSurvivalGameMode::SpawnEnemy()
{
	if (!NavigationSystem || !Enemy)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnerTimerHandle);
		return;
	}

	if (EnemiesAlive >= EnemiesMax)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnerTimerHandle);
		return;
	}

	if (EnemiesToSpawn <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnerTimerHandle);

		if (EnemiesAlive <= 0)
		{
			StartWave();
		}

		return;
	}

	if (!NavigationSystem->K2_GetRandomLocationInNavigableRadius(GetWorld(), FVector::ZeroVector, RandomLocation, 3000.0f))
	{
		return;
	}

	const auto* SpawnedEnemy = GetWorld()->SpawnActor<AEnemy>(Enemy, RandomLocation, FRotator::ZeroRotator);
	if (!SpawnedEnemy)
	{
		return;
	}

	++EnemiesAlive;
	--EnemiesToSpawn;
}

void AFPSurvivalGameMode::EnemyDied()
{
	EnemiesAlive = FMath::Max(0, EnemiesAlive - 1);

	if (GetWorld()->GetTimerManager().IsTimerActive(SpawnerTimerHandle))
	{
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SpawnerTimerHandle,
		this,
		&AFPSurvivalGameMode::SpawnEnemy,
		SpawnRate,
		true);
}

void AFPSurvivalGameMode::StartWave()
{
	if (!Enemy)
	{
		return;
	}

	EnemiesToSpawn = EnemiesAmount;
	++WaveNumber;
	EnemiesAmount += FMath::RoundToInt(EnemiesAmount * 0.5f);

	GetWorld()->GetTimerManager().SetTimer(
		SpawnerTimerHandle,
		this,
		&AFPSurvivalGameMode::SpawnEnemy,
		SpawnRate,
		true,
		SpawnDelay);
}

void AFPSurvivalGameMode::KillEnemies()
{
	for (TActorIterator<AEnemy> EnemyIterator(GetWorld()); EnemyIterator; ++EnemyIterator)
	{
		EnemyIterator->EnemyDead();
		ModifyScore(400);
	}
}

void AFPSurvivalGameMode::ModifyScore(int32 Points)
{
	Score += Points;

	if (PlayerCharacter)
	{
		PlayerCharacter->UpdateHUD(Score, WaveNumber);
	}
}

int32 AFPSurvivalGameMode::GetScore() const
{
	return Score;
}
