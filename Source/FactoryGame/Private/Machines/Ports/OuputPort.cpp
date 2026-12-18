// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/InputPort.h"
#include "Machines/Ports/OutputPort.h"

bool UOutputPort::GrabItem(FConveyorItem& OutItem) const
{
	if (OnGrabRequest.IsBound())
	{
		UE_LOG(LogTemp, Warning, TEXT("Grab on %s owner %s"), *GetName(), *GetOwner()->GetName())
		return OnGrabRequest.Execute(OutItem, this);
	}

	return false;
}

bool UOutputPort::SendItem(const FConveyorItem& Item) const
{
	const UInputPort* InputPort = Cast<UInputPort>(ConnectedPort.Get());
	if (!InputPort) return false;

	UE_LOG(LogTemp, Warning, TEXT("Tries to send item"));

	return InputPort->ReceiveItem(Item);
}

bool UOutputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UInputPort>();
}
