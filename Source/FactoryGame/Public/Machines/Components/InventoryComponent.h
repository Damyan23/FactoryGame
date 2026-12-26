// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Resources/ItemData.h"
#include "InventoryComponent.generated.h"

UENUM()
enum class ESlotRole : uint8 { Input, Output, Storage };

USTRUCT()
struct FInventorySlot
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly) ESlotRole Role;
	UPROPERTY(EditDefaultsOnly) EItemType ItemTypeFilter;
	UPROPERTY(EditAnywhere) TObjectPtr<const UItemData> Item;
	UPROPERTY(EditAnywhere) int32 Count;
	UPROPERTY(EditDefaultsOnly, meta = (ClampMin = 1)) int32 Capacity;

	int32 AddItem(const UItemData* ItemToAdd, const int32 Amount)
	{
		if (IsValid(Item) && Item != ItemToAdd) return Amount;

		const int32 Space = Capacity - Count;
		const int32 Added = FMath::Min(Amount, Space);
		if (Added <= 0) return Amount;

		Item = ItemToAdd;
		Count += Added;
		return Amount - Added;
	}

	int32 OutputItem(int32 Amount)
	{
		if (!IsValid(Item)) return Amount;

		const int32 Removed = FMath::Min(Amount, Count);
		if (Removed <= 0) return Amount;

		Count -= Removed;
		if (Count <= 0) Item = nullptr;

		return Amount - Removed;
	}
};

DECLARE_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FACTORYGAME_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();

	virtual void BeginPlay() override;

	FOnInventoryChanged OnInventoryChanged;

	bool TryInput(const UItemData* Item, const int32 Count = 1);
	bool StageOutput(const UItemData* Item, int32 Count = 1);
	bool TryPushOutput(const UItemData* Item, int32 Count = 1);
	void ConsumeItem(const UItemData* Item, int32 Count = 1);

	int GetItemCount(const UItemData* Item);
	bool HasRoomFor(const UItemData* Item, ESlotRole SlotRole, int32 Count = 1);

	int32 GetSlotIndex(ESlotRole Role, int32 Lane) const;
	const FInventorySlot& GetSlot(int32 SlotIndex) const;
	FInventorySlot* GetSlot(const UItemData* Item, ESlotRole Role);

	bool CanAccept(int32 SlotIndex, const UItemData* Item, int32 Count) const;
	int32 AddToSlot(int32 SlotIndex, const UItemData* Item, int32 Count);
	int32 RemoveFromSlot(int32 SlotIndex, int32 Count);

protected:
	UPROPERTY(EditAnywhere)
	TArray<FInventorySlot> InventorySlots;

private:
	int32 FindSlotForInsert(const UItemData* Item) const;
	int32 FindSlotForOutput(const UItemData* Item) const;

	TArray<int32> InputSlotIndices;
	TArray<int32> OutputSlotIndices;
};
