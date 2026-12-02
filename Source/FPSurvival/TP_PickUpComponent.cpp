// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_PickUpComponent.h"
#include "FPSurvivalGameMode.h"
#include "Variant_Shooter/Weapons/ShooterWeapon.h"
#include "Variant_Shooter/Weapons/ShooterWeaponHolder.h"
#include <Kismet/GameplayStatics.h>



UTP_PickUpComponent::UTP_PickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UTP_PickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UTP_PickUpComponent::OnSphereBeginOverlap);

	gm = Cast<AFPSurvivalGameMode>(GetWorld()->GetAuthGameMode());
}

void UTP_PickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	AFPSurvivalCharacter* Character = Cast<AFPSurvivalCharacter>(OtherActor);
	if(Character != nullptr)
	{
		if (PickUpCost <= 0)
		{
			if (PickUpSound != nullptr)
			{
				UGameplayStatics::PlaySoundAtLocation(this, PickUpSound, Character->GetActorLocation());
			}

			ActivatePowerUp();
		}
	}
}

void UTP_PickUpComponent::DoInteraction(AFPSurvivalCharacter* Character)
{
	if (PickUpSound != nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickUpSound, Character->GetActorLocation());
	}
	if (IsPerk)
	{
		Character->ModifyHealth(100);
		SetSphereRadius(1.f);
	}
	else
	{
		if (ShooterWeaponClass)
		{
			IShooterWeaponHolder* WeaponHolder = Cast<IShooterWeaponHolder>(Character);
			if (!WeaponHolder)
			{
				return;
			}

			WeaponHolder->AddWeaponClass(ShooterWeaponClass);
			OnComponentBeginOverlap.RemoveAll(this);

			if (AActor* PickupOwner = GetOwner())
			{
				PickupOwner->Destroy();
			}

			return;
		}

		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);

		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
	}
	
	
}

void UTP_PickUpComponent::ActivatePowerUp()
{
	gm->KillEnemies();
}
