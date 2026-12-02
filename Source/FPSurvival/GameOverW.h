// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverW.generated.h"

/**
 * 
 */
UCLASS()
class FPSURVIVAL_API UGameOverW : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UButton* PlayAgain;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UButton* QuitGame;

	virtual void NativeConstruct() override;

	UFUNCTION()
	void PlayAgainOnClicked();

	UFUNCTION()
	void QuitGameOnClicked();
};
