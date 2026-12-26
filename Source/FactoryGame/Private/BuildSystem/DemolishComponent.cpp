// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildSystem/DemolishComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Sets default values for this component's properties
UDemolishComponent::UDemolishComponent()
{
	HandledMode = EInteractionMode::Demolish;
}

// Called when the game starts
void UDemolishComponent::BeginPlay()
{
	Super::BeginPlay();

	InteractionModeComponent = GetOwner()->FindComponentByClass<UInteractionModeComponent>();
	InteractionModeComponent->OnModeChanged.AddDynamic(this, &UDemolishComponent::HandleModeChanged);
}

void UDemolishComponent::SetupInput(UEnhancedInputComponent* InputComponent)
{
	Super::SetupInput(InputComponent);


	if (InputComponent)
	{
		InputComponent->BindAction(DemolishAction, ETriggerEvent::Started, this, &UDemolishComponent::OnDemolishPressed);
		InputComponent->BindAction(DemolishAction, ETriggerEvent::Completed, this, &UDemolishComponent::OnDemolishReleased);
	}
}

void UDemolishComponent::OnDemolishPressed()
{
	bIsHolding = true;
	UE_LOG(LogTemp, Warning, TEXT("Right click is pressed"));
}

void UDemolishComponent::OnDemolishReleased()
{
	bIsHolding = false;
	UE_LOG(LogTemp, Warning, TEXT("Right click is released"));
}

// Called every frame
void UDemolishComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AFactoryBuildable* NewTarget = GetTargetedBuildable();

	// If new target is null than we are not looking at any building, including the current one
	if (!IsValid(NewTarget) && IsValid(CurrentTarget))
	{
		CurrentTarget->SetTargeted(false);
		CurrentTarget = nullptr;
	}
		

	if (IsValid(NewTarget) && NewTarget != CurrentTarget)
	{
		if (IsValid(CurrentTarget))
			CurrentTarget->SetTargeted(false);
		NewTarget->SetTargeted(true);
		CurrentTarget = NewTarget;
		HoldTime = 0.f;
	}

	if (!bIsHolding || !CurrentTarget)
	{
		HoldTime = 0.f;
		return;
	}

	HoldTime += DeltaTime;
	if (HoldTime >= DemolishHoldTime)
	{
		AFactoryBuildable* ToDemolish = CurrentTarget;
		CurrentTarget = nullptr;
		HoldTime = 0.f;
		bIsHolding = false;
		ToDemolish->Demolish();
	}
}

AFactoryBuildable* UDemolishComponent::GetTargetedBuildable()
{
	FVector Start;
	FRotator Rotation;
	PlayerController->GetPlayerViewPoint(Start, Rotation);
	const FVector End = Start + Rotation.Vector() * DemolishRange;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());

	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		return Cast<AFactoryBuildable>(Hit.GetActor());
	}
	return nullptr;
}

