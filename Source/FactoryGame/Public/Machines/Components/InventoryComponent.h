// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Resources/ResourceAsset.h"
#include "InventoryComponent.generated.h"

UENUM()
enum class ESlotRole : uint8 { Input, Output, Storage };

USTRUCT()
struct FInventorySlot
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly) ESlotRole Role;
	UPROPERTY(VisibleAnywhere) TObjectPtr<const UResourceAsset> Item;
	UPROPERTY(VisibleAnywhere) int32 Count;
	UPROPERTY(EditDefaultsOnly, meta = (ClampMin = 1)) int32 Capacity;

	void AddItem(const UResourceAsset* ItemToAdd, const int32 Amount)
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

	bool TryInput(const UResourceAsset* Item, const int32 Amount);
	bool TryOutput(const UResourceAsset* Item);

	bool HasRoomFor(const UResourceAsset* Item);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TArray<FInventorySlot> InventorySlots;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	int32 FindSlotForInsert(const UResourceAsset* Item) const;
	int32 FindSlotForOutput(const UResourceAsset* Item) const;
};
