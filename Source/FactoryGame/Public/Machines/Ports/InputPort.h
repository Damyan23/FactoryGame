// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "InputPort.generated.h"

DECLARE_DELEGATE_RetVal_OneParam(bool, FOnTryReceiveItem, const FConveyorItem&);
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

	UPROPERTY(Transient)
	TObjectPtr<UArrowComponent> Arrow;

	virtual void OnRegister() override;
	virtual void BeginPlay() override;

	FOnTryReceiveItem OnTryReceiveItem;

	bool RequestItem(FConveyorItem& OutItem) const;
	bool ReceiveItem(const FConveyorItem& Item) const;
};
