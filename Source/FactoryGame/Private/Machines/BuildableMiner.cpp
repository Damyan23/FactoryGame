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

	return Inventory->HasRoomFor(ResourcePort->ResourceItem, ESlotRole::Output, CurrentPurity * AmountPerMineTick);
}

void ABuildableMiner::DoWorkCycle()
{
	Inventory->StageOutput(CurrentResource, CurrentPurity * AmountPerMineTick);
}
