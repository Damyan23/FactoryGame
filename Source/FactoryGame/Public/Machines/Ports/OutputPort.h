// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "OutputPort.generated.h"

DECLARE_DELEGATE_RetVal_TwoParams(bool, FOnGrabRequest, FConveyorItem&, const UOutputPort*);

/**
 * 
 */
UCLASS(meta = (BlueprintSpawnableComponent))
class FACTORYGAME_API UOutputPort : public UFactoryPortComponent
{
	GENERATED_BODY()
	
public:
	FOnGrabRequest OnGrabRequest;

	UPROPERTY(EditAnywhere)
	int OutputLane = 0;

	bool GrabItem(FConveyorItem& OutItem) const;
	bool SendItem(const FConveyorItem& Item) const;

protected:
	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const override;
};