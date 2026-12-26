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

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	InputSlotIndices.Reset();
	OutputSlotIndices.Reset();

	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		
		if (Slot.Role == ESlotRole::Input)
			InputSlotIndices.Add(i);
		else if (Slot.Role == ESlotRole::Output)
			OutputSlotIndices.Add(i);
	}
}

bool UInventoryComponent::TryInput(const UItemData* Item, const int32 Count)
{
	int InputSlotIndex = FindSlotForInsert(Item);

	UE_LOG(LogTemp, Warning, TEXT("Machine name is %s"), *GetName());
	UE_LOG(LogTemp, Warning, TEXT("Inventory has %i number of slots"), InventorySlots.Num());

	if (InputSlotIndex != INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("Does find a port"));
		InventorySlots[InputSlotIndex].AddItem(Item, Count);
		OnInventoryChanged.Broadcast();
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Does not find a port"));

	return false;
}

bool UInventoryComponent::StageOutput(const UItemData* Item, int32 Count)
{
	int OutputSlotIndex = FindSlotForOutput(Item);
	if (OutputSlotIndex != INDEX_NONE)
	{
		InventorySlots[OutputSlotIndex].AddItem(Item, Count);
		OnInventoryChanged.Broadcast();
		return true;
	}

	return false;
}

bool UInventoryComponent::TryPushOutput(const UItemData* Item, int32 Count)
{
	int OutputSlotIndex = FindSlotForOutput(Item);
	if (OutputSlotIndex != INDEX_NONE)
	{
		InventorySlots[OutputSlotIndex].OutputItem(Count);
		OnInventoryChanged.Broadcast();
		return true;
	}

	return false;
}

void UInventoryComponent::ConsumeItem(const UItemData* Item, int32 Count)
{
	FInventorySlot* InputSlot = GetSlot(Item, ESlotRole::Input);
	if (!InputSlot) return;

	InputSlot->OutputItem(Count);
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

bool UInventoryComponent::HasRoomFor(const UItemData* Item, ESlotRole SlotRole, int32 Count)
{
	for (int i = 0; i < InventorySlots.Num(); i++)
	{
		FInventorySlot& Slot = InventorySlots[i];

		if (Slot.Role != SlotRole) continue;

		return CanAccept(i, Item, Count);
	}

	return false;
}

int32 UInventoryComponent::GetSlotIndex(ESlotRole Role, int32 Lane) const
{
	if (Role == ESlotRole::Input && InputSlotIndices.IsValidIndex(Lane))
		return InputSlotIndices[Lane];
	else if (Role == ESlotRole::Output && OutputSlotIndices.IsValidIndex(Lane))
		return OutputSlotIndices[Lane];

	return INDEX_NONE;
}

const FInventorySlot& UInventoryComponent::GetSlot(int32 SlotIndex) const
{
	return InventorySlots[SlotIndex];
}

FInventorySlot* UInventoryComponent::GetSlot(const UItemData* Item, ESlotRole Role)
{
	for (int i = 0; i < InventorySlots.Num(); i ++)
	{
		FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role != Role || Slot.Item != Item)
			continue;

		return &Slot;
	}

	return nullptr;
}


bool UInventoryComponent::CanAccept(int32 SlotIndex, const UItemData* Item, int32 Count) const
{
	const FInventorySlot& Slot = GetSlot(SlotIndex);
	if ((!Slot.Item || Slot.Item == Item) && Slot.Count + Count <= Slot.Capacity) return true;

	return false;
}

int32 UInventoryComponent::AddToSlot(int32 SlotIndex, const UItemData* Item, int32 Count)
{
	if (CanAccept(SlotIndex, Item, Count))
	{
		FInventorySlot& Slot = InventorySlots[SlotIndex];
		int32 LeftoverItems = Slot.AddItem(Item, Count);
		OnInventoryChanged.Broadcast();
		return LeftoverItems;
	}

	return Count;
}

int32 UInventoryComponent::RemoveFromSlot(int32 SlotIndex, int32 Count)
{
	FInventorySlot& Slot = InventorySlots[SlotIndex];
	int32 LeftoverItems = Slot.OutputItem(Count);
	OnInventoryChanged.Broadcast();
	return LeftoverItems;
}


int32 UInventoryComponent::FindSlotForInsert(const UItemData* Item) const
{
	if (!IsValid(Item)) return INDEX_NONE;

	UE_LOG(LogTemp, Warning, TEXT("ok so the item is valid"));

	int32 FirstEmptySlot = INDEX_NONE;
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		const FInventorySlot& Slot = InventorySlots[i];
		if (Slot.Role == ESlotRole::Output) continue;
		if (Slot.ItemTypeFilter != Item->ItemType) continue;

		UE_LOG(LogTemp, Warning, TEXT("Finds slots with the same item type"));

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

