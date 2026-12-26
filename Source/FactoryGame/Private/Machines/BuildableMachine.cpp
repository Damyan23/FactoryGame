// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableMachine.h"

ABuildableMachine::ABuildableMachine()
{
	Inventory = CreateDefaultSubobject<UInventoryComponent>("Inventory");
}

void ABuildableMachine::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(WorkTimer, this, &ABuildableMachine::OnWorkTick, WorkInterval, true);
	UpdateWorkingState(EMachineState::Working);

	if (!ensure(Inventory)) return;
	Inventory->OnInventoryChanged.AddUObject(this, &ABuildableMachine::HandleInventoryChanged);
}

bool ABuildableMachine::TryOutputItem(FConveyorItem& OutItem, const UOutputPort* Port)
{
	if (!Port || !Inventory)
		return false;

	int32 SlotIndex = Inventory->GetSlotIndex(ESlotRole::Output, Port->OutputLane);
	if (SlotIndex == INDEX_NONE)
		return false;

	const FInventorySlot& Slot = Inventory->GetSlot(SlotIndex);
	if (!Slot.Item)
		return false;

	const UItemData* Item = Slot.Item;
	const int32 Leftover = Inventory->RemoveFromSlot(SlotIndex, 1);
	if (Leftover != 0)
		return false;

	OutItem.ItemDataID = Item->GetPrimaryAssetId();
	OutItem.ItemData = Item;
	OutItem.Distance = 0.f;
	return true;
}

void ABuildableMachine::HandleInventoryChanged()
{
	if (CanWork())
		UpdateWorkingState(EMachineState::Working);
	else UpdateWorkingState(EMachineState::Idle);
}

void ABuildableMachine::UpdateWorkingState(const EMachineState NewState)
{
	if (CurrentState == NewState) return;
	switch (NewState)
	{
		case EMachineState::Idle: StopWorking(); break;
		case EMachineState::Working: StartWorking(); break;
	}

	OnMachineStateChanged(NewState);
	CurrentState = NewState;
}

bool ABuildableMachine::CanWork() const
{
	return true;
}

void ABuildableMachine::DoWorkCycle()
{
}

void ABuildableMachine::OnWorkTick()
{
	if (CanWork()) DoWorkCycle();
	else UpdateWorkingState(EMachineState::Idle);
}

void ABuildableMachine::StartWorking() const
{
	UE_LOG(LogTemp, Warning, TEXT("%s started"), *GetName());
	GetWorldTimerManager().UnPauseTimer(WorkTimer);
}

void ABuildableMachine::StopWorking() const
{
	UE_LOG(LogTemp, Warning, TEXT("%s stopped"), *GetName());
	GetWorldTimerManager().PauseTimer(WorkTimer);
}
