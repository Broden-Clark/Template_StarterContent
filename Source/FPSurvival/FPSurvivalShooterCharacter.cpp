// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSurvivalShooterCharacter.h"

float AFPSurvivalShooterCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	return AFPSurvivalCharacter::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
}
