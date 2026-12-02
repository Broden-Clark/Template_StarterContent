// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Variant_Shooter/Weapons/ShooterWeapon.h"
#include "FPSurvivalShooterWeapon.generated.h"

class USoundBase;

/**
 * Project-owned Shooter weapon extension that adds firing audio without modifying
 * the engine template weapon implementation.
 */
UCLASS(Abstract)
class FPSURVIVAL_API AFPSurvivalShooterWeapon : public AShooterWeapon
{
	GENERATED_BODY()

protected:
	/** Sound played from the weapon muzzle whenever a shot is fired */
	UPROPERTY(EditAnywhere, Category="Audio")
	TObjectPtr<USoundBase> FireSound;

	/** Fires the weapon and plays its configured shot sound */
	virtual void Fire() override;
};
