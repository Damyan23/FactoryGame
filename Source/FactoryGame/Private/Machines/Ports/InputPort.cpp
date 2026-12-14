// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/InputPort.h"

#include "Machines/Ports/OutputPort.h"


bool UInputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UOutputPort>();
}

void UInputPort::BeginPlay()
{
	Super::BeginPlay();
}

bool UInputPort::RequestItem(FConveyorItem& OutItem) const
{
	const UOutputPort* OutputPort = Cast<UOutputPort>(ConnectedPort.Get());
	if (!OutputPort) return false;
	return OutputPort->GrabItem(OutItem);
}

bool UInputPort::ReceiveItem(const FConveyorItem& Item) const
{
	if (!OnTryReceiveItem.IsBound()) return false;
	return OnTryReceiveItem.Execute(Item);
}