// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Variant_Shooter/ShooterCharacter.h"
#include "FPSurvivalShooterCharacter.generated.h"

/**
 * Project-owned Shooter character integration that routes damage into the
 * FPS Survival health and game-over system.
 */
UCLASS(Abstract)
class FPSURVIVAL_API AFPSurvivalShooterCharacter : public AShooterCharacter
{
	GENERATED_BODY()

public:
	/** Uses the project health implementation instead of the template health implementation. */
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;
};
