// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Components/InventoryComponent.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

bool UInventoryComponent::TryInput(const UResourceAsset* Item, const int32 Amount)
{
	int InputSlotIndex = FindSlotForInsert(Item);

	UE_LOG(LogTemp, Warning, TEXT("Tries to input item"));

	if (InputSlotIndex != INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("Item is input"));

		InventorySlots[InputSlotIndex].AddItem(Item, Amount);
		OnInventoryChanged.Broadcast();
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Index of slot is -1, or it didnt find a slot"));

	return false;
}

bool UInventoryComponent::TryOutput(const UResourceAsset* Item)
{
	int OutputSlotIndex = FindSlotForOutput(Item);
	if (OutputSlotIndex != INDEX_NONE)
	{
		InventorySlots[OutputSlotIndex].OutputItem();
		OnInventoryChanged.Broadcast();
		return true;
	}

	return false;
}

bool UInventoryComponent::HasRoomFor(const UResourceAsset* Item)
{
	for (int i = 0; i < InventorySlots.Num(); i++)
	{
		if (!IsValid(InventorySlots[i].Item) || InventorySlots[i].Item != Item) continue;
		
		if (InventorySlots[i].Count < InventorySlots[i].Capacity) return true;
		
		return false;
	}

	return false;
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

int32 UInventoryComponent::FindSlotForInsert(const UResourceAsset* Item) const
{
	UE_LOG(LogTemp, Warning, TEXT("Item passed is invalid? %hhd"), IsValid(Item))

	if (!IsValid(Item)) return INDEX_NONE;
	
	int32 FirstEmptySlot = INDEX_NONE;
	for (int32 i = 0; i < InventorySlots.Num(); i ++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role == ESlotRole::Output) continue;

		if (!IsValid(Slot.Item) && FirstEmptySlot == INDEX_NONE)
		{
			FirstEmptySlot = i;
			UE_LOG(LogTemp, Warning, TEXT("Ok so find emptry slot with index %i"), i);
			continue;
		}

		if (Slot.Item == Item && Slot.Count < Slot.Capacity) return i;
	}

	return FirstEmptySlot;
}

int32 UInventoryComponent::FindSlotForOutput(const UResourceAsset* Item) const
{
	if (!IsValid(Item)) return INDEX_NONE;

	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role == ESlotRole::Input) continue;

		if (Slot.Item == Item && Slot.Count > 0) return i;
	}

	return INDEX_NONE;
}

