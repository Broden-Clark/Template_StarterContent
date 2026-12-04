//Enemy1.cpp
#include "Enemy1.h"
#include "FPSurvivalCharacter.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"

// Sets default values
AEnemy1::AEnemy1()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEnemy1::BeginPlay()
{
	Super::BeginPlay();
	Enemy1AIC = Cast<AAIController>(GetController());
	SeekPlayer();
}

// Called every frame
void AEnemy1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemy1::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemy1::SeekPlayer()
{
    GetWorld()->GetTimerManager().SetTimer(SeekPlayerTH, this, &AEnemy1::SeekPlayer, 0.25f, true);
	if (PlayerREF)
	{
		Enemy1AIC->MoveToLocation(PlayerREF->GetActorLocation(), StoppingDistance, true);
	}
	else
	{
		PlayerREF = Cast<AFPSurvivalCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());
		SeekPlayer();
	}
}