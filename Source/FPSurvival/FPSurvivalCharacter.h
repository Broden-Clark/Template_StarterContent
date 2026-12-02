// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "FPSurvivalCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UGameOverW;
class UPlayerHUD;
class UTP_PickUpComponent;
class UPrimitiveComponent;
class AFPSurvivalGameMode;
class AFPSurvivalPlayerController;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class AFPSurvivalCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	/** HUD widget to spawn for the local player */
	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UPlayerHUD> PlayerHUDClass;

	/** Game-over widget to spawn when health reaches zero */
	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UGameOverW> GameOverClass;

	UPROPERTY()
	TObjectPtr<UPlayerHUD> PlayerHUD;

	UPROPERTY()
	TObjectPtr<UGameOverW> GameOverWidget;

	UPROPERTY()
	TObjectPtr<UTP_PickUpComponent> PickUpComponent;

	UPROPERTY()
	TObjectPtr<AFPSurvivalGameMode> GameMode;

	UPROPERTY()
	TObjectPtr<AFPSurvivalPlayerController> FPSurvivalPlayerController;

	/** Maximum health available to the player. */
	UPROPERTY(EditDefaultsOnly, Category="Health", meta=(ClampMin="1"))
	int32 MaxHealth = 100;

	/** Current player health. */
	UPROPERTY(VisibleInstanceOnly, Category="Health")
	int32 CurrentHealth = 100;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Interact Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* InteractAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;
	
public:
	AFPSurvivalCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:
	/** Applies damage through the project-owned health system. */
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	/** Applies a signed health change to the player. */
	void ModifyHealth(int32 HealthDelta);

	/** Returns the player's current health. */
	int32 GetCurrentHealth() const { return CurrentHealth; }

	/** Returns the player's maximum health. */
	int32 GetMaxHealth() const { return MaxHealth; }

	/** Updates the optional gameplay HUD. */
	void UpdateHUD(int32 Score, int32 Wave);

private:
	void ShowGameOver();

	UFUNCTION()
	void OnPlayerInteractOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnPlayerInteractOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void Interact();

};

