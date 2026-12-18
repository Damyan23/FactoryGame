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
	UE_LOG(LogTemp, Warning, TEXT("[%s] TryOutputItem called, Port=%s"),
		*GetName(), Port ? *Port->GetName() : TEXT("NULL"));

	if (!Port || !Inventory)
	{
		UE_LOG(LogTemp, Error, TEXT("[%s] Bail: Port or Inventory is null"), *GetName());
		return false;
	}

	const int32 SlotIndex = Inventory->GetSlotIndex(ESlotRole::Output, Port->OutputLane);
	if (SlotIndex == INDEX_NONE)
	{
		UE_LOG(LogTemp, Error, TEXT("[%s] Bail: lane %d has no output slot (check slot roles in BP / OutputLane on port)"),
			*GetName(), Port->OutputLane);
		return false;
	}

	const FInventorySlot& Slot = Inventory->GetSlot(SlotIndex);
	if (!Slot.Item)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Bail: lane %d -> slot %d is empty (Count=%d)"),
			*GetName(), Port->OutputLane, SlotIndex, Slot.Count);
		return false;
	}

	const UItemData* Item = Slot.Item;
	const int32 Leftover = Inventory->RemoveFromSlot(SlotIndex, 1);
	if (Leftover == 0)
	{
		OutItem.ItemDataID = Item->GetPrimaryAssetId();
		UE_LOG(LogTemp, Warning, TEXT("[%s] OK: gave %s from slot %d, %d left"),
			*GetName(), *Item->GetName(), SlotIndex, Inventory->GetSlot(SlotIndex).Count);
		return true;
	}

	UE_LOG(LogTemp, Error, TEXT("[%s] Bail: RemoveFromSlot returned %d (slot %d had %d)"),
		*GetName(), Leftover, SlotIndex, Slot.Count);
	return false;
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
	DoWorkCycle();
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
