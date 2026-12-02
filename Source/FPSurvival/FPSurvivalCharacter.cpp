// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSurvivalCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FPSurvival.h"
#include "FPSurvivalGameMode.h"
#include "FPSurvivalPlayerController.h"
#include "GameOverW.h"
#include "PlayerHUD.h"
#include "TP_PickUpComponent.h"

AFPSurvivalCharacter::AFPSurvivalCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void AFPSurvivalCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	FPSurvivalPlayerController = Cast<AFPSurvivalPlayerController>(GetController());
	GameMode = Cast<AFPSurvivalGameMode>(GetWorld()->GetAuthGameMode());

	GetCapsuleComponent()->OnComponentBeginOverlap.AddUniqueDynamic(this, &AFPSurvivalCharacter::OnPlayerInteractOverlapBegin);
	GetCapsuleComponent()->OnComponentEndOverlap.AddUniqueDynamic(this, &AFPSurvivalCharacter::OnPlayerInteractOverlapEnd);

	if (!PlayerHUDClass || !FPSurvivalPlayerController)
	{
		return;
	}

	PlayerHUD = CreateWidget<UPlayerHUD>(FPSurvivalPlayerController, PlayerHUDClass);
	if (!PlayerHUD)
	{
		return;
	}

	PlayerHUD->AddToPlayerScreen();
	PlayerHUD->ShowStats(GameMode ? GameMode->GetScore() : 0, 0);
}

void AFPSurvivalCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetCapsuleComponent()->OnComponentBeginOverlap.RemoveDynamic(this, &AFPSurvivalCharacter::OnPlayerInteractOverlapBegin);
	GetCapsuleComponent()->OnComponentEndOverlap.RemoveDynamic(this, &AFPSurvivalCharacter::OnPlayerInteractOverlapEnd);

	if (PlayerHUD)
	{
		PlayerHUD->RemoveFromParent();
		PlayerHUD = nullptr;
	}

	if (GameOverWidget)
	{
		GameOverWidget->RemoveFromParent();
		GameOverWidget = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AFPSurvivalCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AFPSurvivalCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AFPSurvivalCharacter::DoJumpEnd);

		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AFPSurvivalCharacter::Interact);
		}

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::LookInput);
	}
	else
	{
		UE_LOG(LogFPSurvival, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

float AFPSurvivalCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	if (CurrentHealth <= 0 || DamageAmount <= 0.0f)
	{
		return 0.0f;
	}

	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (ActualDamage <= 0.0f)
	{
		return 0.0f;
	}

	const int32 PreviousHealth = CurrentHealth;
	ModifyHealth(-FMath::CeilToInt(ActualDamage));
	return static_cast<float>(PreviousHealth - CurrentHealth);
}

void AFPSurvivalCharacter::ModifyHealth(int32 HealthDelta)
{
	if (HealthDelta == 0 || CurrentHealth <= 0)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth + HealthDelta, 0, MaxHealth);
	UE_LOG(LogTemp, Log, TEXT("Player health: %d/%d"), CurrentHealth, MaxHealth);

	if (CurrentHealth > 0)
	{
		return;
	}

	ShowGameOver();
}

void AFPSurvivalCharacter::ShowGameOver()
{
	if (!GameOverClass || GameOverWidget || !FPSurvivalPlayerController)
	{
		return;
	}

	GameOverWidget = CreateWidget<UGameOverW>(FPSurvivalPlayerController, GameOverClass);
	if (!GameOverWidget)
	{
		return;
	}

	GameOverWidget->AddToPlayerScreen();
}

void AFPSurvivalCharacter::UpdateHUD(int32 Score, int32 Wave)
{
	if (!PlayerHUD)
	{
		return;
	}

	PlayerHUD->ShowStats(Score, Wave);
}

void AFPSurvivalCharacter::OnPlayerInteractOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PickUpComponent = Cast<UTP_PickUpComponent>(OtherComp);
	if (!PickUpComponent || PickUpComponent->PickUpCost <= 0 || !PlayerHUD)
	{
		return;
	}

	const auto CostText = FText::Format(
		NSLOCTEXT("FPSurvival", "ScoreCost", "Score cost: {0}"),
		FText::AsNumber(PickUpComponent->PickUpCost));
	PlayerHUD->ChangeText(CostText);
}

void AFPSurvivalCharacter::OnPlayerInteractOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!Cast<UTP_PickUpComponent>(OtherComp))
	{
		return;
	}

	PickUpComponent = nullptr;

	if (PlayerHUD)
	{
		PlayerHUD->ChangeText(FText::GetEmpty());
	}
}

void AFPSurvivalCharacter::Interact()
{
	if (!PickUpComponent || !GameMode)
	{
		return;
	}

	if (GameMode->GetScore() < PickUpComponent->PickUpCost)
	{
		return;
	}

	GameMode->ModifyScore(-PickUpComponent->PickUpCost);
	PickUpComponent->DoInteraction(this);
	PickUpComponent = nullptr;

	if (PlayerHUD)
	{
		PlayerHUD->ChangeText(FText::GetEmpty());
	}
}


void AFPSurvivalCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AFPSurvivalCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AFPSurvivalCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AFPSurvivalCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AFPSurvivalCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AFPSurvivalCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}
