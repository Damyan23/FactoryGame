// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/InputPort.h"
#include "Machines/Ports/OutputPort.h"

bool UOutputPort::TryOutputItem(FConveyorItem Item)
{
	if (ConnectedPort.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Goes into try output"));
		return Cast<UInputPort>(ConnectedPort)->TryImportItem(Item);
	}

	UE_LOG(LogTemp, Warning, TEXT("Port is not valid"));

	return false;
}

bool UOutputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UInputPort>();
}
