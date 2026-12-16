// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Conveyors/BuildableConveyor.h"

#include "Machines/FactoryPortComponent.h"

void ABuildableConveyor::BeginPlay()
{
	Super::BeginPlay();

	ConveyorLength = FVector::Distance(InputPorts[0]->GetComponentLocation(), OutputPorts[0]->GetComponentLocation());

	if (bDebugSpawnItems)
	{
		DrawDebugLine(GetWorld(), InputPorts[0]->GetComponentLocation(), OutputPorts[0]->GetComponentLocation(), FColor::Green, true, 1, 5);

		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, [&]
		{
			if (InputPorts.IsEmpty()) return;

			FConveyorItem Item;
			TryImportItem(Item);

		}, 1.0f, true);
	}
}

void ABuildableConveyor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (HasRoomAtStart())
	{
		FConveyorItem Item;
		if (!InputPorts[0]->RequestItem(Item))
			UE_LOG(LogTemp, Warning, TEXT("Request item returns false"));

		if (Item.ItemDataID.IsValid())
			TryImportItem(Item);
		else UE_LOG(LogTemp, Warning, TEXT("Item id is invalid"));
	}

	MoveItems(DeltaSeconds);
}

bool ABuildableConveyor::HasRoomAtStart()
{
	FConveyorItem LastItemOnConveyor;
	if (!Items.IsEmpty())
		LastItemOnConveyor = Items.Last();

	if (Items.IsEmpty() || LastItemOnConveyor.Distance >= MinSpacing)
	{
		return true;
	}

	return false;
}

bool ABuildableConveyor::TryImportItem(const FConveyorItem& Item)
{
	FConveyorItem ItemCopy = Item;
	ItemCopy.Distance /= ConveyorLength;

	if (HasRoomAtStart())
	{
		Items.Push(ItemCopy);
		return true;
	}
	
	return false;
}

float ABuildableConveyor::GetEntranceClearance() const
{
	if (Items.IsEmpty()) return FLT_MAX;
	
	return Items.Last().Distance;
}

void ABuildableConveyor::MoveItems(float DeltaSeconds)
{
	UInputPort* InputPort = InputPorts[0];
	UOutputPort* OutputPort = OutputPorts[0];

	float FrontLimit = ConveyorLength;
	if (OutputPort->GetConnectedPort().IsValid())
	{
		if (ABuildableConveyor* Next = Cast<ABuildableConveyor>(OutputPort->GetConnectedPort()->GetOwner()))
			FrontLimit = ConveyorLength + Next->GetEntranceClearance() - MinSpacing;
	}

	for (int32 i = 0; i < Items.Num(); i++)
	{
		FConveyorItem& Item = Items[i];
		const float Limit = (i == 0) ? FrontLimit : Items[i - 1].Distance - MinSpacing;
		Item.Distance = FMath::Min(Item.Distance + ConveyorSpeed * DeltaSeconds, Limit);
		FVector DrawLocation = InputPort->GetComponentLocation() + (OutputPort->GetComponentLocation() - InputPort->GetComponentLocation()).GetSafeNormal() * Item.Distance;
		DrawDebugSphere(GetWorld(), DrawLocation, 5, 10, FColor::Green);
	}

	if (Items.Num() > 0 && Items[0].Distance >= ConveyorLength && OutputPort->SendItem(Items[0]))
		Items.RemoveAt(0);
}