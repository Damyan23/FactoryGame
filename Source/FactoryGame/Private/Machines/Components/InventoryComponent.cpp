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

bool UInventoryComponent::TryInput(const UItemData* Item, const int32 Amount)
{
	int InputSlotIndex = FindSlotForInsert(Item);

	if (InputSlotIndex != INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("Does find a port"));
		InventorySlots[InputSlotIndex].AddItem(Item, Amount);
		OnInventoryChanged.Broadcast();
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Does not find a port"));

	return false;
}

bool UInventoryComponent::TryOutput(const UItemData* Item)
{
	int OutputSlotIndex = FindSlotForOutput(Item);
	if (OutputSlotIndex != INDEX_NONE)
	{
		InventorySlots[OutputSlotIndex].AddItem(Item, 1);
		OnInventoryChanged.Broadcast();
		return true;
	}

	return false;
}

void UInventoryComponent::ConsumeItem(const UItemData* Item)
{
	int InputSlotIndex = FindSlotForInsert(Item);

	if (InputSlotIndex == INDEX_NONE) return;

	UE_LOG(LogTemp, Warning, TEXT("Does find a port"));
	InventorySlots[InputSlotIndex].OutputItem();
	OnInventoryChanged.Broadcast();
}

int UInventoryComponent::GetItemCount(const UItemData* Item)
{
	for (int i = 0; i < InventorySlots.Num(); i++)
	{
		if (IsValid(InventorySlots[i].Item) && InventorySlots[i].Item == Item)
			return InventorySlots[i].Count;
	}

	return 0;
}

bool UInventoryComponent::HasRoomFor(const UItemData* Item, ESlotRole SlotRole)
{
	for (int i = 0; i < InventorySlots.Num(); i++)
	{
		// If slot is empty, that means that we can fill it in, so we can return true
		if (!IsValid(InventorySlots[i].Item) && InventorySlots[i].Role == SlotRole) return true;

		if (IsValid(InventorySlots[i].Item) && InventorySlots[i].Item != Item) continue;
		
		if (InventorySlots[i].Count < InventorySlots[i].Capacity) return true;
	}

	return false;
}


int32 UInventoryComponent::FindSlotForInsert(const UItemData* Item) const
{
	if (!IsValid(Item)) return INDEX_NONE;

	int32 FirstEmptySlot = INDEX_NONE;
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role == ESlotRole::Output) continue;
		if (Slot.ItemTypeFilter != Item->ItemType) continue;

		if (!IsValid(Slot.Item) && FirstEmptySlot == INDEX_NONE)
		{
			FirstEmptySlot = i;
			continue;
		}

		if (Slot.Item == Item && Slot.Count < Slot.Capacity) return i;
	}

	return FirstEmptySlot;
}


int32 UInventoryComponent::FindSlotForOutput(const UItemData* Item) const
{
	if (!IsValid(Item)) return INDEX_NONE;

	int32 FirstEmptySlot = INDEX_NONE;
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role == ESlotRole::Input) continue;

		if (!IsValid(Slot.Item) && FirstEmptySlot == INDEX_NONE)
		{
			FirstEmptySlot = i;
			continue;
		}

		if (Slot.Item == Item && Slot.Count > 0) return i;
	}

	return FirstEmptySlot;
}

