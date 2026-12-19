// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Conveyors/BuildableConveyor.h"

#include "Engine/AssetManager.h"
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
	if (!HasRoomAtStart()) return false;

	FConveyorItem ItemCopy = Item;
	ItemCopy.Distance = 0.f;
	ItemCopy.InstanceIdx = AcquireInstance(ItemCopy, GetItemTransform(0.f));
	Items.Push(ItemCopy);
	return true;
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

		if (auto* ISM = GetISM(Item.ItemData))
			ISM->UpdateInstanceTransform(Item.InstanceIdx, GetItemTransform(Item.Distance), true, false);
	}

	if (Items.Num() > 0 && Items[0].Distance >= ConveyorLength && OutputPort->SendItem(Items[0]))
	{
		const FConveyorItem Done = Items[0];
		Items.RemoveAt(0);
		ReleaseInstance(Done.ItemData, Done.InstanceIdx);
	}
		
}

UInstancedStaticMeshComponent* ABuildableConveyor::GetISM(const UItemData* Item)
{
	if (!Item || !Item->ItemMesh) return nullptr;

	if (auto* Found = ItemISMs.FindRef(Item)) return Found;

	auto* ISM = NewObject<UInstancedStaticMeshComponent>(this);
	ISM->SetStaticMesh(Item->ItemMesh);
	ISM->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	ISM->SetupAttachment(RootComponent);
	ISM->RegisterComponent();
	ItemISMs.Add(Item, ISM);
	return ISM;
}

int32 ABuildableConveyor::AcquireInstance(const FConveyorItem& Item, const FTransform& T)
{
	auto* ISM = GetISM(Item.ItemData);
	TArray<int32>& Free = FreeIndices.FindOrAdd(Item.ItemData);
	if (Free.Num() > 0)
	{
		int Idx = Free.Pop();
		ISM->UpdateInstanceTransform(Idx, T, true, true);
		return Idx;
	}

	return ISM->AddInstance(T, true);
}

void ABuildableConveyor::ReleaseInstance(const UItemData* Item, int32 Idx)
{
	FTransform Hidden(FQuat::Identity, FVector::ZeroVector, FVector::ZeroVector);
	GetISM(Item)->UpdateInstanceTransform(Idx, Hidden, true, true);
	FreeIndices.FindOrAdd(Item).Add(Idx);
}

FTransform ABuildableConveyor::GetItemTransform(float Distance) const
{
	const FVector A = InputPorts[0]->GetComponentLocation();
	const FVector B = OutputPorts[0]->GetComponentLocation();
	const FVector Dir = (B - A).GetSafeNormal();
	return FTransform(Dir.Rotation(), A + Dir * Distance);
}
