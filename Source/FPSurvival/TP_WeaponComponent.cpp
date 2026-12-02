// Copyright Epic Games, Inc. All Rights Reserved.


#include "TP_WeaponComponent.h"
#include "FPSurvival.h"
#include "FPSurvivalCharacter.h"
#include "FPSurvivalProjectile.h"
#include "RotationBounceComponent.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Animation/AnimInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"

namespace
{
	const FName LEGACY_GRIP_SOCKET_NAME(TEXT("GripPoint"));
	const FName LEGACY_GRIP_BONE_NAME(TEXT("middle_01_r"));
	const FName HAND_GRIP_SOCKET_NAME(TEXT("HandGrip_R"));
	const FName DEFAULT_MUZZLE_SOCKET_NAME(TEXT("Muzzle"));
	constexpr float MAX_AIM_DISTANCE = 10000.0f;
}

// Sets default values for this component's properties
UTP_WeaponComponent::UTP_WeaponComponent()
{
	// Default offset from the character location for projectiles to spawn
	MuzzleOffset = FVector(100.0f, 0.0f, 10.0f);
	MuzzleSocketName = DEFAULT_MUZZLE_SOCKET_NAME;
	CharacterGripSocketName = HAND_GRIP_SOCKET_NAME;
}


void UTP_WeaponComponent::Fire()
{
	if (!Character || !Character->GetController())
	{
		return;
	}

	// Try and fire a projectile
	if (ProjectileClass)
	{
		UWorld* const World = GetWorld();
		APlayerController* const PlayerController = Cast<APlayerController>(Character->GetController());
		if (World && PlayerController && PlayerController->PlayerCameraManager)
		{
			const FVector AimStart = PlayerController->PlayerCameraManager->GetCameraLocation();
			const FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
			const FVector AimEnd = AimStart + (CameraRotation.Vector() * MAX_AIM_DISTANCE);

			FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(WeaponAimTrace), true, Character);
			QueryParams.AddIgnoredActor(GetOwner());

			FHitResult AimHit;
			World->LineTraceSingleByChannel(AimHit, AimStart, AimEnd, ECC_Visibility, QueryParams);
			const FVector AimTarget = AimHit.bBlockingHit ? AimHit.ImpactPoint : AimEnd;

			const FVector SpawnLocation = DoesSocketExist(MuzzleSocketName)
				? GetSocketLocation(MuzzleSocketName)
				: AimStart + CameraRotation.RotateVector(MuzzleOffset);
			const FRotator SpawnRotation = (AimTarget - SpawnLocation).Rotation();
	
			// Set Spawn Collision Handling Override
			FActorSpawnParameters ActorSpawnParams;
			ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
			ActorSpawnParams.Owner = Character;
			ActorSpawnParams.Instigator = Character;
	
			// Spawn the projectile at the muzzle
			World->SpawnActor<AFPSurvivalProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, ActorSpawnParams);
		}
	}
	
	// Try and play the sound if specified
	if (FireSound != nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, Character->GetActorLocation());
	}
	
	// Try and play a firing animation if specified
	if (FireAnimation != nullptr)
	{
		// Get the animation object for the arms mesh
		UAnimInstance* AnimInstance = Character->GetFirstPersonMesh()->GetAnimInstance();
		if (AnimInstance != nullptr)
		{
			AnimInstance->Montage_Play(FireAnimation, 1.f);
		}
	}
}

bool UTP_WeaponComponent::AttachWeapon(AFPSurvivalCharacter* TargetCharacter)
{
	Character = TargetCharacter;

	// Check that the character is valid, and has no weapon component yet
	if (Character == nullptr)
	{
		return false;
	}
	if (Character->GetInstanceComponents().FindItemByClass<UTP_WeaponComponent>())
	{
		Character->ClearInstanceComponents(false);

		TArray<AActor*> ChildActors;
		Character->GetAttachedActors(ChildActors);

		for (AActor* Actor : ChildActors)
		{
			Actor->Destroy();
		}
	}

	USkeletalMeshComponent* FirstPersonMesh = Character->GetFirstPersonMesh();
	if (!FirstPersonMesh)
	{
		UE_LOG(LogFPSurvival, Error, TEXT("Cannot attach weapon: character has no first-person mesh."));
		return false;
	}

	if (AActor* WeaponOwner = GetOwner())
	{
		if (URotationBounceComponent* RotationBounceComponent = WeaponOwner->FindComponentByClass<URotationBounceComponent>())
		{
			RotationBounceComponent->SetComponentTickEnabled(false);
			RotationBounceComponent->Deactivate();
		}
	}

	FName WeaponSocketName = CharacterGripSocketName;
	if (!WeaponSocketName.IsNone() && !FirstPersonMesh->DoesSocketExist(WeaponSocketName))
	{
		WeaponSocketName = NAME_None;
	}

	if (WeaponSocketName.IsNone() && FirstPersonMesh->DoesSocketExist(LEGACY_GRIP_SOCKET_NAME))
	{
		WeaponSocketName = LEGACY_GRIP_SOCKET_NAME;
	}
	else if (WeaponSocketName.IsNone() && FirstPersonMesh->DoesSocketExist(HAND_GRIP_SOCKET_NAME))
	{
		WeaponSocketName = HAND_GRIP_SOCKET_NAME;
	}
	else if (WeaponSocketName.IsNone() && FirstPersonMesh->DoesSocketExist(LEGACY_GRIP_BONE_NAME))
	{
		WeaponSocketName = LEGACY_GRIP_BONE_NAME;
	}

	if (WeaponSocketName.IsNone())
	{
		UE_LOG(LogFPSurvival, Error, TEXT("Cannot attach weapon: mesh %s has no compatible grip socket or bone."), *GetNameSafe(FirstPersonMesh->GetSkeletalMeshAsset()));
		return false;
	}

	// Attach the weapon to the First Person Character
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	if (!AttachToComponent(FirstPersonMesh, AttachmentRules, WeaponSocketName))
	{
		UE_LOG(LogFPSurvival, Error, TEXT("Failed to attach weapon to socket or bone %s."), *WeaponSocketName.ToString());
		return false;
	}


	SetRelativeLocationAndRotation(GripRelativeLocation, GripRelativeRotation);
	SetRelativeScale3D(FVector::OneVector);

	UE_LOG(LogFPSurvival, Log, TEXT("Attached weapon to %s on %s. Relative location: %s. Relative rotation: %s."), *WeaponSocketName.ToString(), *GetNameSafe(FirstPersonMesh->GetSkeletalMeshAsset()), *GripRelativeLocation.ToString(), *GripRelativeRotation.ToString());

	if (USkeletalMeshComponent* CharacterMesh = Character->GetMesh())
	{
		if (ThirdPersonAnimInstanceClass)
		{
			CharacterMesh->SetAnimInstanceClass(ThirdPersonAnimInstanceClass);
		}
	}

	if (FirstPersonAnimInstanceClass)
	{
		FirstPersonMesh->SetAnimInstanceClass(FirstPersonAnimInstanceClass);
	}

	UE_LOG(LogFPSurvival, Log, TEXT("Equipped animations. First-person class: %s. Third-person class: %s."), *GetNameSafe(FirstPersonAnimInstanceClass.Get()), *GetNameSafe(ThirdPersonAnimInstanceClass.Get()));

	// add the weapon as an instance component to the character
	Character->AddInstanceComponent(this);

	// Set up action bindings
	if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Set the priority of the mapping to 1, so that it overrides the Jump action with the Fire action when using touch input
			Subsystem->AddMappingContext(FireMappingContext, 1);
		}

		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			// Fire
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &UTP_WeaponComponent::Fire);
		}
	}

	return true;
}
void UTP_WeaponComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Character != nullptr)
	{
		if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				Subsystem->RemoveMappingContext(FireMappingContext);
			}
		}

		Character = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}
