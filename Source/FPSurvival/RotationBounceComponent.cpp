// Fill out your copyright notice in the Description page of Project Settings.


#include "RotationBounceComponent.h"

// Sets default values for this component's properties
URotationBounceComponent::URotationBounceComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	PitchValue = 0.f;
	YawValue = 0.f;
	RollValue = 0.f;

	Amplitude = 100.f;
	Frequency = 2.f;
	RunningTime = 0;
	// ...
}


// Called when the game starts
void URotationBounceComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void URotationBounceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	FRotator NewRotation = FRotator(PitchValue, YawValue, RollValue);
	FQuat QuatRotation = FQuat(NewRotation);
	GetOwner()->AddActorLocalRotation(QuatRotation, false, 0, ETeleportType::None);

	RunningTime += DeltaTime;
	float DeltaHeight = Amplitude * FMath::Sin(Frequency * RunningTime);
	FVector Offset = FVector(0, 0, DeltaHeight * DeltaTime);
	GetOwner()->AddActorLocalOffset(Offset);

	// ...
}

