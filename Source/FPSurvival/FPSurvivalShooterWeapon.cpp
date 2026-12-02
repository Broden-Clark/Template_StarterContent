// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSurvivalShooterWeapon.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"

void AFPSurvivalShooterWeapon::Fire()
{
	if (!bIsFiring)
	{
		return;
	}

	Super::Fire();

	if (!FireSound)
	{
		return;
	}

	const USkeletalMeshComponent* WeaponMesh = GetFirstPersonMesh();
	const FVector SoundLocation = WeaponMesh && WeaponMesh->DoesSocketExist(MuzzleSocketName)
		? WeaponMesh->GetSocketLocation(MuzzleSocketName)
		: GetActorLocation();

	UGameplayStatics::PlaySoundAtLocation(this, FireSound, SoundLocation);
}
