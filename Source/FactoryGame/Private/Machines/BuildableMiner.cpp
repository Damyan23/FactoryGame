// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableMiner.h"

#include "Machines/Ports/ResourcePort.h"

ABuildableMiner::ABuildableMiner()
{
	ResourceInputPort = CreateDefaultSubobject<UResourceInputPort>("ResourceInputPort");

	ResourceInputPort->SetupAttachment(Mesh);

	Inventory = CreateDefaultSubobject<UInventoryComponent>("Inventory");
}

void ABuildableMiner::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(MiningTimer, this, &ABuildableMiner::OnMineTick, MiningSpeed, true);
	UpdateMiningState(EMineState::Working);

	Inventory->OnInventoryChanged.AddUObject(this, &ABuildableMiner::HandleInventoryChanged);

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

void ABuildableMiner::HandleInventoryChanged()
{
	if (!ResourceInputPort->GetConnectedPort().IsValid())
	{
		UpdateMiningState(EMineState::Idle);
		return;
	}
	TWeakObjectPtr<UResourcePort> ResourcePort = Cast<UResourcePort>(ResourceInputPort->GetConnectedPort());
	if (!ResourcePort.IsValid())
	{
		UpdateMiningState(EMineState::Idle);
		return;
	}

	if (Inventory->HasRoomFor(ResourcePort->ResourceItem))
		UpdateMiningState(EMineState::Working);
	else UpdateMiningState(EMineState::Idle);
}

void ABuildableMiner::UpdateMiningState(const EMineState NewState)
{
	if (CurrentState == NewState) return;
	switch (NewState)
	{
		case EMineState::Idle: StopMining(); break;
		case EMineState::Working: StartMining(); break;
		
	}

	CurrentState = NewState;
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

void ABuildableMiner::OnMineTick()
{
	Inventory->TryInput(CurrentResource, CurrentPurity * AmountPerMineTick);
}

void ABuildableMiner::StartMining() const 
{
	UE_LOG(LogTemp, Warning, TEXT("Miner started"));
	GetWorldTimerManager().UnPauseTimer(MiningTimer);
}

void ABuildableMiner::StopMining() const
{
	UE_LOG(LogTemp, Warning, TEXT("Miner stopped"));
	GetWorldTimerManager().PauseTimer(MiningTimer);
}
