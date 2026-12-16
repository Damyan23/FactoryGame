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
	UPROPERTY(VisibleAnywhere) TObjectPtr<const UItemData> Item;
	UPROPERTY(VisibleAnywhere) int32 Count;
	UPROPERTY(EditDefaultsOnly, meta = (ClampMin = 1)) int32 Capacity;

	void AddItem(const UItemData* ItemToAdd, const int32 Amount)
	{
		if (!IsValid(Item)) Item = ItemToAdd;
		Count = FMath::Min(Count + Amount, Capacity);
	}

	void OutputItem()
	{
		if (Count > 0)
			Count--;
		else
			Item = nullptr;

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

	FOnInventoryChanged OnInventoryChanged;

	bool TryInput(const UItemData* Item, const int32 Amount);
	bool TryOutput(const UItemData* Item);

	void ConsumeItem(const UItemData* Item);
	int GetItemCount(const UItemData* Item);
	bool HasRoomFor(const UItemData* Item, ESlotRole SlotRole);

protected:
	UPROPERTY(EditAnywhere)
	TArray<FInventorySlot> InventorySlots;

private:
	int32 FindSlotForInsert(const UItemData* Item) const;
	int32 FindSlotForOutput(const UItemData* Item) const;
};
