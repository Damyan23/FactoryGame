// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/InputPort.h"

#include "Machines/Ports/OutputPort.h"


bool UInputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UOutputPort>();
}

bool UInputPort::TryImportItem(FConveyorItem Item) const
{
	UE_LOG(LogTemp, Warning, TEXT("Goes into try import item"));

	if (!OnTryReceiveItem.IsBound())
	{
		UE_LOG(LogTemp, Warning, TEXT("Delegate not bound"));
		return false;
	}

	return OnTryReceiveItem.Execute(Item);
}
