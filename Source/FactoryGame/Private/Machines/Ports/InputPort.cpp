// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/InputPort.h"

#include "Components/ArrowComponent.h"
#include "Machines/Ports/OutputPort.h"


bool UInputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UOutputPort>();
}

void UInputPort::OnRegister()
{
	Super::OnRegister();

	if (Arrow || !GetOwner()) return;

	Arrow = NewObject<UArrowComponent>(GetOwner(), NAME_None, RF_Transient);
	Arrow->SetupAttachment(this);
	Arrow->SetHiddenInGame(false);
	Arrow->ArrowSize = 1.5f;
	Arrow->RegisterComponent();
}

void UInputPort::BeginPlay()
{
	Super::BeginPlay();
}

bool UInputPort::RequestItem(FConveyorItem& OutItem) const
{
	const UOutputPort* OutputPort = Cast<UOutputPort>(ConnectedPort.Get());
	if (!OutputPort) return false;

	UE_LOG(LogTemp, Warning, TEXT("Request item does not return false"));
	return OutputPort->GrabItem(OutItem);
}

bool UInputPort::ReceiveItem(const FConveyorItem& Item) const
{
	if (!OnTryReceiveItem.IsBound()) return false;

	UE_LOG(LogTemp, Warning, TEXT("On try recieve item is bound"));

	return OnTryReceiveItem.Execute(Item);
}