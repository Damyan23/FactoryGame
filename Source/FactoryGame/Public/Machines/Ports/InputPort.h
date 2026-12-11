// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "InputPort.generated.h"


DECLARE_DELEGATE_RetVal_OneParam(bool, FOnTryReceiveItem, FConveyorItem);
/**
 * 
 */
UCLASS(meta = (BlueprintSpawnableComponent))
class FACTORYGAME_API UInputPort : public UFactoryPortComponent
{
	GENERATED_BODY()


protected:
	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const override;


public:
	FOnTryReceiveItem OnTryReceiveItem;
	/**
	 * Tries to import an item into the machine, to which the port is connected, inventory
	 * @param Item The item to input
	 * @return False if the machine is full. True if the item was successfully transferred
	 */
	bool TryImportItem(FConveyorItem Item) const;
};
