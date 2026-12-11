// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "OutputPort.generated.h"

/**
 * 
 */
UCLASS(meta = (BlueprintSpawnableComponent))
class FACTORYGAME_API UOutputPort : public UFactoryPortComponent
{
	GENERATED_BODY()
	
public:
	bool TryOutputItem(FConveyorItem Item);

protected:
	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const override;
};