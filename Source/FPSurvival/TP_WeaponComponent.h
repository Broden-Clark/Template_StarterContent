// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/SkeletalMeshComponent.h"
#include "TP_WeaponComponent.generated.h"

class AFPSurvivalCharacter;
class UAnimInstance;

UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FPSURVIVAL_API UTP_WeaponComponent : public USkeletalMeshComponent
{
	GENERATED_BODY()

public:
	/** Projectile class to spawn */
	UPROPERTY(EditDefaultsOnly, Category=Projectile)
	TSubclassOf<class AFPSurvivalProjectile> ProjectileClass;

	/** Sound to play each time we fire */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	USoundBase* FireSound;
	
	/** AnimMontage to play each time we fire */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	UAnimMontage* FireAnimation;

	/** Animation class used by the owner's first-person mesh while this weapon is equipped */
	UPROPERTY(EditDefaultsOnly, Category = Animation)
	TSubclassOf<UAnimInstance> FirstPersonAnimInstanceClass;

	/** Animation class used by the owner's third-person mesh while this weapon is equipped */
	UPROPERTY(EditDefaultsOnly, Category = Animation)
	TSubclassOf<UAnimInstance> ThirdPersonAnimInstanceClass;

	/** Fallback muzzle offset in camera space when the weapon mesh has no muzzle socket */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	FVector MuzzleOffset;

	/** Socket on the weapon mesh where projectiles originate */
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	FName MuzzleSocketName;

	/** Character socket or bone used to attach this weapon */
	UPROPERTY(EditDefaultsOnly, Category = Attachment)
	FName CharacterGripSocketName;

	/** Weapon location relative to the configured character grip */
	UPROPERTY(EditDefaultsOnly, Category = Attachment)
	FVector GripRelativeLocation;

	/** Weapon rotation relative to the configured character grip */
	UPROPERTY(EditDefaultsOnly, Category = Attachment)
	FRotator GripRelativeRotation;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputMappingContext* FireMappingContext;

	/** Fire Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputAction* FireAction;

	/** Sets default values for this component's properties */
	UTP_WeaponComponent();

	/** Attaches the actor to a FirstPersonCharacter */
	UFUNCTION(BlueprintCallable, Category="Weapon")
	bool AttachWeapon(AFPSurvivalCharacter* TargetCharacter);

	/** Make the weapon Fire a Projectile */
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void Fire();

protected:
	/** Ends gameplay for this component. */
	UFUNCTION()
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	/** The Character holding this weapon*/
	AFPSurvivalCharacter* Character;
};
