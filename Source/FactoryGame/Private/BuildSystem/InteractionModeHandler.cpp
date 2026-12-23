// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildSystem/InteractionModeHandler.h"

#include "EnhancedInputSubsystems.h"
#include "FactoryGame.h"

// Sets default values for this component's properties
UInteractionModeHandler::UInteractionModeHandler()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	// ...
}


// Called when the game starts
void UInteractionModeHandler::BeginPlay()
{
	Super::BeginPlay();

	PlayerController = Cast<APlayerController>(Cast<APawn>(GetOwner())->GetController());
	PlayerController->bShowMouseCursor = true;

	GridSubsystem = GetWorld()->GetSubsystem<UGridSubsystem>();

	InteractionModeComponent = GetOwner()->FindComponentByClass<UInteractionModeComponent>();
	InteractionModeComponent->OnModeChanged.AddDynamic(this, &UInteractionModeHandler::HandleModeChanged);
}

void UInteractionModeHandler::HandleModeChanged(EInteractionMode OldMode, EInteractionMode NewMode)
{
	if (NewMode == HandledMode)
		EnterInteractionMode();
	else if (OldMode == HandledMode)
		ExitInteractionMode();
}

void UInteractionModeHandler::EnterInteractionMode()
{
	SetComponentTickEnabled(true);

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())->AddMappingContext(InteractionModeBindingContext, 1);
}

void UInteractionModeHandler::ExitInteractionMode()
{
	SetComponentTickEnabled(false);

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())->RemoveMappingContext(InteractionModeBindingContext);
}

FVector UInteractionModeHandler::GetMousePosition() const
{
	ECollisionChannel CollisionChannel = ECC_BuildSurface;
	FHitResult HitResult;

	if (!PlayerController->GetHitResultUnderCursor(CollisionChannel, false, HitResult)) return FVector::ZeroVector;

	return HitResult.Location;
}


