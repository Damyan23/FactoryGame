// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildSystem/BuildComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "FactoryGame.h"
#include "Grid/GridSubsystem.h"

class UEnhancedInputLocalPlayerSubsystem;
// Sets default values for this component's properties
UBuildComponent::UBuildComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	// ...
}


// Called when the game starts
void UBuildComponent::BeginPlay()
{
	Super::BeginPlay();

	PlayerController = Cast<APlayerController>(Cast<APawn>(GetOwner())->GetController());	
	PlayerController->bShowMouseCursor = true;

	InteractionModeComponent = GetOwner()->FindComponentByClass<UInteractionModeComponent>();
	InteractionModeComponent->OnModeChanged.AddDynamic(this, &UBuildComponent::HandleModeChanged);

	GridSubsystem = GetWorld()->GetSubsystem<UGridSubsystem>();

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
	if (InputComponent)
	{
		InputComponent->BindAction(BuildSelectAction, ETriggerEvent::Started, this, &UBuildComponent::OnSelectSlot);
		InputComponent->BindAction(BuildRotateAction, ETriggerEvent::Started, this, &UBuildComponent::OnRotateBuilding);
		InputComponent->BindAction(BuildConfirmAction, ETriggerEvent::Started, this, &UBuildComponent::OnConfirmBuilding);
	}
}


void UBuildComponent::HandleModeChanged(EInteractionMode OldMode, EInteractionMode NewMode)
{
	if (OldMode == EInteractionMode::Build)
		ExitBuildingState();
	else if (NewMode == EInteractionMode::Build)
		EnterBuildingState();
}

void UBuildComponent::OnSelectSlot(const FInputActionValue& Value)
{
	const int32 Index = FMath::RoundToInt(Value.Get<float>()) - 1;
	if (!MachinesData.IsValidIndex(Index)) return;

	CurrentMachineDataAsset = Cast<UMachineData>(MachinesData[Index].LoadSynchronous());
	if (!IsValid(CurrentMachineDataAsset)) return;

	InteractionModeComponent->SetMode(EInteractionMode::Build);

	SpawnBuildingPreview(CurrentMachineDataAsset->BuildingClass.LoadSynchronous());
}

void UBuildComponent::EnterBuildingState()
{
	SetComponentTickEnabled(true);

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())->AddMappingContext(BuildingMappingContext, 1);
}

void UBuildComponent::SpawnBuildingPreview(TSubclassOf<AFactoryBuildable> MachineClass)
{
	if (!MachineClass || !PlayerController ||
		!GridSubsystem) return;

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

	CurrentDirection = EGridDirection::North;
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

void UBuildComponent::ExitBuildingState()
{
	SetComponentTickEnabled(false);

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())->RemoveMappingContext(BuildingMappingContext);
	OnDeselectBuilding();
}

void UBuildComponent::OnDeselectBuilding()
{
	CurrentMachinePreview->ResetPreviewMesh();
	CurrentMachinePreview->SetActorHiddenInGame(true);
	CurrentMachineDataAsset = nullptr;
}


FVector UBuildComponent::GetMousePosition() const
{
	ECollisionChannel CollisionChannel = ECC_BuildSurface;
	FHitResult HitResult;

	if (!PlayerController->GetHitResultUnderCursor(CollisionChannel, false, HitResult)) return FVector::ZeroVector;

	return HitResult.Location;
}

