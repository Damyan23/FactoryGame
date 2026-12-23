// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildSystem/BuildComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "FactoryGame.h"
#include "Grid/GridSubsystem.h"

class UEnhancedInputLocalPlayerSubsystem;

UBuildComponent::UBuildComponent()
{
	HandledMode = EInteractionMode::Build;
}


// Called when the game starts
void UBuildComponent::BeginPlay()
{
	Super::BeginPlay();

	InteractionModeComponent->OnSlotSelected.AddDynamic(this, &UBuildComponent::OnSelectSlot);

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	CurrentMachinePreview = GetWorld()->SpawnActor<ABuildPreview>(ABuildPreview::StaticClass(), FVector::Zero(), FRotator::ZeroRotator, SpawnParameters);
	CurrentMachinePreview->SetActorHiddenInGame(true);
}



// Called every frame
void UBuildComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateMachinePreviewPosition();
}

void UBuildComponent::SetupInput(UEnhancedInputComponent* InputComponent)
{
	Super::SetupInput(InputComponent);

	if (InputComponent)
	{
		InputComponent->BindAction(BuildRotateAction, ETriggerEvent::Started, this, &UBuildComponent::OnRotateBuilding);
		InputComponent->BindAction(BuildConfirmAction, ETriggerEvent::Started, this, &UBuildComponent::OnConfirmBuilding);
	}
}

void UBuildComponent::OnSelectSlot(const int32 Index)
{
	if (!MachinesData.IsValidIndex(Index)) return;

	CurrentMachineDataAsset = Cast<UMachineData>(MachinesData[Index].LoadSynchronous());
	if (!IsValid(CurrentMachineDataAsset)) return;

	SpawnBuildingPreview(CurrentMachineDataAsset->BuildingClass.LoadSynchronous());
}


void UBuildComponent::SpawnBuildingPreview(TSubclassOf<AFactoryBuildable> MachineClass)
{
	if (!MachineClass || !PlayerController ||
		!GridSubsystem) return;

	CurrentDirection = EGridDirection::North;

	UStaticMeshComponent* MachineMesh = Cast<UStaticMeshComponent>(MachineClass->GetDefaultObject<AFactoryBuildable>()->GetComponentByClass(UStaticMeshComponent::StaticClass()));

	CurrentMachinePreview->SetPreviewMesh(MachineMesh->GetStaticMesh(), FTransform::Identity);
	CurrentMachinePreview->SetActorHiddenInGame(false);
}

void UBuildComponent::OnRotateBuilding(const FInputActionValue& Value)
{
	int32 CurrentIndex = static_cast<int32>(CurrentDirection);
	int32 Delta = static_cast<int32>(Value.Get<float>());
	int32 NumDirections = static_cast<int32>(EGridDirection::Count);
	int32 NewIndex = (CurrentIndex + Delta + NumDirections) % NumDirections;

	FRotator NewRotation(0.f, NewIndex * 90.f, 0.f);
	CurrentMachinePreview->SetActorRotation(NewRotation);
	CurrentDirection = static_cast<EGridDirection>(NewIndex);
}


void UBuildComponent::OnConfirmBuilding()
{
	if (!IsValid(CurrentMachinePreview) || InteractionModeComponent->GetMode() != EInteractionMode::Build) return;

	FIntPoint CellPosition = GridSubsystem->WorldToCell(GetMousePosition());

	if (!GridSubsystem->IsAreaFree(CellPosition, CurrentDirection, CurrentMachineDataAsset->Size)) return;

	FVector SpawnLocation = GridSubsystem->GetFootprintCenter(CellPosition, CurrentDirection, CurrentMachineDataAsset->Size);
	FRotator SpawnRotation(0.f, static_cast<int32>(CurrentDirection) * 90.f, 0.f);

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AFactoryBuildable* MachineToBuild = GetWorld()->SpawnActor<AFactoryBuildable>(CurrentMachineDataAsset->BuildingClass.LoadSynchronous(),
		SpawnLocation, SpawnRotation, SpawnParameters);

	if (!GridSubsystem->OccupyWithMachine(CellPosition, CurrentDirection, CurrentMachineDataAsset->Size, MachineToBuild)) return;
}

void UBuildComponent::ExitInteractionMode()
{
	Super::ExitInteractionMode();
	OnDeselectBuilding();
}


void UBuildComponent::UpdateMachinePreviewPosition()
{
	if (!IsValid(CurrentMachinePreview) || !IsValid(CurrentMachineDataAsset)
		|| InteractionModeComponent->GetMode() != EInteractionMode::Build) return;

	CurrentMachinePreview->SetActorLocation(
		GridSubsystem->GetFootprintCenter(GridSubsystem->WorldToCell(GetMousePosition()), 
			CurrentDirection, CurrentMachineDataAsset->Size));


	// DEF NEEDS TO BE REDONE
	FIntPoint CellPosition = GridSubsystem->WorldToCell(GetMousePosition());
	if (!GridSubsystem->IsAreaFree(CellPosition, CurrentDirection, CurrentMachineDataAsset->Size))
		CurrentMachinePreview->SetPreviewInvalid();
	else
		CurrentMachinePreview->SetPreviewValid();
}

void UBuildComponent::OnDeselectBuilding()
{
	CurrentMachinePreview->ResetPreviewMesh();
	CurrentMachinePreview->SetActorHiddenInGame(true);
	CurrentDirection = EGridDirection::North;
	CurrentMachineDataAsset = nullptr;
}

