// Fill out your copyright notice in the Description page of Project Settings.
#include "BuildSystem/InteractionModeComponent.h"
#include "EnhancedInputComponent.h"

// Sets default values for this component's properties
UInteractionModeComponent::UInteractionModeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UInteractionModeComponent::SetupInput(UEnhancedInputComponent* InputComponent)
{
	if (InputComponent)
	{
		InputComponent->BindAction(BuildSelectAction, ETriggerEvent::Started, this, &UInteractionModeComponent::SlotSelected);
		InputComponent->BindAction(DemolishEnterAction, ETriggerEvent::Started, this, &UInteractionModeComponent::OnDemolishMode);
		InputComponent->BindAction(StateExitAction, ETriggerEvent::Started, this, &UInteractionModeComponent::ResetToDefaultState);
	}
}

void UInteractionModeComponent::SlotSelected(const FInputActionValue& Value)
{
	SetMode(EInteractionMode::Build);
	OnSlotSelected.Broadcast(FMath::RoundToInt(Value.Get<float>()) - 1);
}

void UInteractionModeComponent::OnDemolishMode()
{
	SetMode(EInteractionMode::Demolish);
}

void UInteractionModeComponent::SetMode(const EInteractionMode NewMode)
{
	if (CurrentInteractionMode == NewMode) return;

	const EInteractionMode OldMode = CurrentInteractionMode;
	CurrentInteractionMode = NewMode;
	OnModeChanged.Broadcast(OldMode, NewMode);
}

void UInteractionModeComponent::ResetToDefaultState()
{
	SetMode(EInteractionMode::Default);
}

