// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableMiner.h"

#include "Machines/Ports/ResourcePort.h"

ABuildableMiner::ABuildableMiner()
{
	ResourceInputPort = CreateDefaultSubobject<UResourceInputPort>("ResourceInputPort");

	ResourceInputPort->SetupAttachment(Mesh);
}

void ABuildableMiner::BeginPlay()
{
	Super::BeginPlay();

	if (!ensure(ResourceInputPort)) return;
	if (!ResourceInputPort->GetConnectedPort().IsValid()) return;
	TWeakObjectPtr<UResourcePort> ResourcePort = Cast<UResourcePort>(ResourceInputPort->GetConnectedPort());
	if (!ResourcePort.IsValid()) return;
	
	CurrentResource = ResourcePort->ResourceItem;
	CurrentPurity = ResourcePort->Purity;
}

void ABuildableMiner::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ABuildableMiner::CanWork() const
{
	if (!ResourceInputPort->GetConnectedPort().IsValid()) return false;
	TWeakObjectPtr<UResourcePort> ResourcePort = Cast<UResourcePort>(ResourceInputPort->GetConnectedPort());
	if (!ResourcePort.IsValid()) return false;

	return Inventory->HasRoomFor(ResourcePort->ResourceItem, ESlotRole::Storage);
}

void ABuildableMiner::DoWorkCycle()
{
	Inventory->TryInput(CurrentResource, CurrentPurity * AmountPerMineTick);
}

bool ABuildableMiner::TryOutputItem(FConveyorItem& OutItem)
{
	if (!IsValid(CurrentResource))
	{
		UE_LOG(LogTemp, Warning, TEXT("Current Resource is null"));
		return false;
	}
	if (!Inventory->TryOutput(CurrentResource))
	{
		UE_LOG(LogTemp, Warning, TEXT("Inventory component returns false"));
		return false;
	}

	OutItem.ItemDataID = CurrentResource->GetPrimaryAssetId();
	return true;
}
