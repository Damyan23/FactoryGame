// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/BuildableMachine.h"
#include "Ports/ResourceInputPort.h"
#include "BuildableMiner.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableMiner : public ABuildableMachine
{
	GENERATED_BODY()
	
public:
	ABuildableMiner();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	virtual bool TryOutputItem(FConveyorItem& OutItem) override;

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UResourceInputPort> ResourceInputPort;

	UPROPERTY(EditDefaultsOnly, Category = "Miner")
	int AmountPerMineTick = 3;

	virtual bool CanWork() const override;
	virtual void DoWorkCycle() override;

private:
	UPROPERTY()
	TObjectPtr<UItemData> CurrentResource;
	int CurrentPurity;
};
