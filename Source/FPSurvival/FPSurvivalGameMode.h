// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FPSurvivalGameMode.generated.h"

class AEnemy;
class AFPSurvivalCharacter;
class UNavigationSystemV1;

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class AFPSurvivalGameMode : public AGameModeBase
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UNavigationSystemV1> NavigationSystem;

	UPROPERTY(EditDefaultsOnly, Category="Spawning")
	TSubclassOf<AEnemy> Enemy;

	UPROPERTY()
	TObjectPtr<AFPSurvivalCharacter> PlayerCharacter;

	FTimerHandle SpawnerTimerHandle;
	int32 EnemiesAmount = 5;
	int32 EnemiesMax = 30;
	int32 EnemiesToSpawn = 0;
	int32 EnemiesAlive = 0;
	int32 SpawnDelay = 5;
	int32 SpawnRate = 1;
	int32 WaveNumber = 0;
	int32 Score = 100;
	FVector RandomLocation = FVector::ZeroVector;

public:
	AFPSurvivalGameMode();

	void EnemyDied();
	void KillEnemies();
	void ModifyScore(int32 Points);
	int32 GetScore() const;

protected:
	virtual void BeginPlay() override;

private:
	void SpawnEnemy();
	void StartWave();
};



