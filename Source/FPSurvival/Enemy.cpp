// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "FPSurvivalCharacter.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "FPSurvivalGameMode.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlayerAttackCollisionDetection =
		CreateDefaultSubobject<USphereComponent>(TEXT("Player AttackCollision Detection"));
	PlayerAttackCollisionDetection->SetupAttachment(RootComponent);

	DamageCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Damage Collision"));
	DamageCollision->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();

	health = 100;

	EnemyAIC = Cast<AAIController>(GetController());
	if (EnemyAIC)
	{
		if (UPathFollowingComponent* PathFollowingComponent = EnemyAIC->GetPathFollowingComponent())
		{
			PathFollowingComponent->OnRequestFinished.AddUObject(this, &AEnemy::OnAIMovedCompleted);
		}
	}

	GameMode = Cast<AFPSurvivalGameMode>(GetWorld()->GetAuthGameMode());

	AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;

	PlayerAttackCollisionDetection->OnComponentBeginOverlap.AddDynamic(this,
		&AEnemy::OnPlayerAttackOverlapBegin);
	PlayerAttackCollisionDetection->OnComponentEndOverlap.AddDynamic(this,
		&AEnemy::OnPlayerAttackOverlapEnd);

	DamageCollision->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OnDealDamageOverlapBegin);

	SeekPlayer();
}
// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AEnemy::TakeDamage(float Damage, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* damageCauser)
{
	UE_LOG(LogTemp, Warning, TEXT("Enemy damaged"));
	health -= Damage;

	GameMode->ModifyScore(10);

	if (health <= 0)
	{
		GameMode->ModifyScore(100);
		EnemyDead();
	}

	return Damage;
}

void AEnemy::OnAIMovedCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (!CanAttackPlayer || !AnimInstance || !EnemyAttackAnimation)
	{
		return;
	}

	GetWorld()->GetTimerManager().ClearTimer(SeekPlayerTH);
	AnimInstance->Montage_Play(EnemyAttackAnimation);
}
void AEnemy::AttackAnimationEnded()
{
	if (!CanAttackPlayer || !AnimInstance || !EnemyAttackAnimation)
	{
		return;
	}

	AnimInstance->Montage_Play(EnemyAttackAnimation);
}

void AEnemy::SetCanDealDamage(bool bEnabled)
{
	CanDealDamage = bEnabled;
	if (!CanDealDamage)
	{
		return;
	}

	TryDealDamageToPlayer();
}

void AEnemy::TryDealDamageToPlayer()
{
	if (!PlayerREF || !CanAttackPlayer || !CanDealDamage)
	{
		return;
	}

	const auto AppliedDamage = UGameplayStatics::ApplyDamage(
		PlayerREF,
		AttackDamage,
		GetController(),
		this,
		UDamageType::StaticClass());

	if (AppliedDamage <= 0.0f)
	{
		return;
	}

	CanDealDamage = false;
	UE_LOG(LogTemp, Log, TEXT("Enemy dealt %.0f damage to player"), AppliedDamage);
}

void AEnemy::OnPlayerAttackOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PlayerREF = Cast<AFPSurvivalCharacter>(OtherActor);

	if (PlayerREF)
	{
		CanAttackPlayer = true;
		UE_LOG(LogTemp, Warning, TEXT("Overlap started"));

	}
}

void AEnemy::OnPlayerAttackOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	PlayerREF = Cast<AFPSurvivalCharacter>(OtherActor);

	if (PlayerREF)
	{
		CanAttackPlayer = false;

		UE_LOG(LogTemp, Warning, TEXT("Overlap ended"));

		SeekPlayer();
	}
}

void AEnemy::OnDealDamageOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PlayerREF = Cast<AFPSurvivalCharacter>(OtherActor);
	TryDealDamageToPlayer();
}

void AEnemy::SeekPlayer()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	World->GetTimerManager().SetTimer(SeekPlayerTH, this, &AEnemy::SeekPlayer, 0.25f, true);

	if (AnimInstance && EnemyAttackAnimation && AnimInstance->Montage_IsPlaying(EnemyAttackAnimation))
	{
		UE_LOG(LogTemp, Warning, TEXT("Montage is still playing"));
		return;
	}

	if (!PlayerREF)
	{
		const auto* PlayerController = World->GetFirstPlayerController();
		if (PlayerController)
		{
			PlayerREF = Cast<AFPSurvivalCharacter>(PlayerController->GetCharacter());
		}
	}

	if (!PlayerREF || !EnemyAIC)
	{
		return;
	}

	EnemyAIC->MoveToLocation(PlayerREF->GetActorLocation(), StoppingDistance, true);
}
void AEnemy::EnemyDead()
{
	GameMode->EnemyDied();
	DropPowerUp();
	Destroy();
}

void AEnemy::DropPowerUp()
{
	int prob = FMath::RandRange(0, 100);

	if (prob <= 10)
	{
		GetWorld()->SpawnActor<AActor>(PowerUp, GetActorTransform());
	}
}

