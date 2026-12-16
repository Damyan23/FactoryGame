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
