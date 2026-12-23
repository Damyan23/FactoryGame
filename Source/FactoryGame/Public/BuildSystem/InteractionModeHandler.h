// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "InteractionMode.h"
#include "InteractionModeComponent.h"
#include "Components/ActorComponent.h"
#include "Grid/GridSubsystem.h"
#include "InteractionModeHandler.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Abstract )
class FACTORYGAME_API UInteractionModeHandler : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> InteractionModeBindingContext;

	// Sets default values for this component's properties
	UInteractionModeHandler();

	virtual void SetupInput(UEnhancedInputComponent* InputComponent) {};

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void HandleModeChanged(EInteractionMode OldMode, EInteractionMode NewMode);

	FVector GetMousePosition() const;

	UPROPERTY()
	TObjectPtr<UInteractionModeComponent> InteractionModeComponent;

	UPROPERTY(VisibleAnywhere, Category = "Mode")
	EInteractionMode HandledMode = EInteractionMode::Default;

	UPROPERTY()
	TObjectPtr<UGridSubsystem> GridSubsystem;

	UPROPERTY()
	TObjectPtr<APlayerController> PlayerController;

	virtual void EnterInteractionMode();
	virtual void ExitInteractionMode();


};
