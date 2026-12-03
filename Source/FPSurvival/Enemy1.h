// Enemy1.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemy1.generated.h"

UCLASS()
class FPSURVIVAL_API AEnemy1 : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy1();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	class AFPSurvivalCharacter* PlayerREF;
	class AAIController* Enemy1AIC;

	UPROPERTY(EditAnywhere)
	float StoppingDistance = 100.0f;

	FTimerHandle SeekPlayerTH;
	
	UFUNCTION()
	void SeekPlayer();
};