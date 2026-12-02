// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

UCLASS()
class FPSURVIVAL_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	class AFPSurvivalGameMode* GameMode;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool CanAttackPlayer;

	int health;

	class AFPSurvivalCharacter* PlayerREF;
	class AAIController* EnemyAIC;

	UPROPERTY(EditAnywhere)
	float StoppingDistance = 100.0f;

	/** Damage dealt by a successful melee attack. */
	UPROPERTY(EditDefaultsOnly, Category="Combat", meta=(ClampMin="0.0"))
	float AttackDamage = 25.0f;

	UPROPERTY(EditAnywhere)
	class USphereComponent* PlayerAttackCollisionDetection;

	UPROPERTY(EditAnywhere)
	class UAnimMontage* EnemyAttackAnimation;

	/** Whether the current attack montage is inside its damage window. */
	UPROPERTY(BlueprintGetter=GetCanDealDamage, BlueprintSetter=SetCanDealDamage)
	bool CanDealDamage = false;

	UPROPERTY(EditAnywhere)
	class UBoxComponent* DamageCollision;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AActor> PowerUp;

	class UAnimInstance* AnimInstance;

	FTimerHandle SeekPlayerTH;

	virtual float TakeDamage
	(
		float Damage,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* damageCauser
	) override;


	void OnAIMovedCompleted(struct FAIRequestID RequestID, const struct FPathFollowingResult& Result);

	UFUNCTION(BlueprintCallable)
	void AttackAnimationEnded();

	/** Returns whether the current attack montage can deal damage. */
	UFUNCTION(BlueprintPure, Category="Combat")
	bool GetCanDealDamage() const { return CanDealDamage; }

	/** Updates the montage damage window and resolves a hit when it opens. */
	UFUNCTION(BlueprintCallable, Category="Combat")
	void SetCanDealDamage(bool bEnabled);

	UFUNCTION()
	void OnPlayerAttackOverlapBegin(class UPrimitiveComponent* OverlappedComponent, 
		class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnPlayerAttackOverlapEnd(class UPrimitiveComponent* OverlappedComponent,
		class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnDealDamageOverlapBegin(class UPrimitiveComponent* OverlappedComponent,
		class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void SeekPlayer();

	void EnemyDead();
	void DropPowerUp();

private:
	void TryDealDamageToPlayer();
};
