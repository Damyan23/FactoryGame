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
		UE_LOG(LogTemp, Warning, TEXT("tries to import"));
		FConveyorItem Item;
		if (!InputPorts[0]->RequestItem(Item))
			UE_LOG(LogTemp, Warning, TEXT("Request item returns false"));

		if (Item.Distance > ConveyorLength)
			Item.Distance -= ConveyorLength;
		if (Item.ItemDataID.IsValid())
			TryImportItem(Item);
		else UE_LOG(LogTemp, Warning, TEXT("item id is invalid"));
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
	if (HasRoomAtStart())
	{
		Items.Push(Item);
		UE_LOG(LogTemp, Warning, TEXT("Imports item"));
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
	for (int32 i = 0; i < Items.Num(); i++)
	{
		FConveyorItem& Item = Items[i];

		UInputPort* InputPort = InputPorts[0];
		UOutputPort* OutputPort = OutputPorts[0];

		if (i == 0)
		{
			
			if (OutputPort->GetConnectedPort().IsValid() && IsValid(OutputPort->GetConnectedPort()->GetOwner()))
			{
				if (ABuildableConveyor* ConnectedConveyor = Cast<ABuildableConveyor>(OutputPort->GetConnectedPort()->GetOwner()))
					Item.Distance = FMath::Min(Item.Distance + ConveyorSpeed * DeltaSeconds,
						ConveyorLength + ConnectedConveyor->GetEntranceClearance() - MinSpacing);
			}
			else
				Item.Distance = FMath::Min(Item.Distance + ConveyorSpeed * DeltaSeconds, ConveyorLength);

			if (Item.Distance >= ConveyorLength)
				if (OutputPorts[0]->SendItem(Item))
					Items.RemoveAt(i);
		}
		else
		{
			Item.Distance = FMath::Min(Item.Distance + ConveyorSpeed * DeltaSeconds, Items[i - 1].Distance - MinSpacing);
		}

		FVector DrawLocation = InputPort->GetComponentLocation() + (OutputPort->GetComponentLocation() - InputPort->GetComponentLocation()).GetSafeNormal() * Item.Distance;
		DrawDebugSphere(GetWorld(), DrawLocation, 5, 10, FColor::Green);
	}
}