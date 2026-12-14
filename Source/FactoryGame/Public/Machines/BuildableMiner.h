// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InventoryComponent.h"
#include "Machines/FactoryBuildable.h"
#include "Ports/ResourceInputPort.h"
#include "BuildableMiner.generated.h"

UENUM()
enum EMineState { Working, Idle };

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableMiner : public AFactoryBuildable
{
	GENERATED_BODY()
	
public:
	ABuildableMiner();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	void HandleInventoryChanged();
	void UpdateMiningState(const EMineState NewState);
	virtual bool TryOutputItem(FConveyorItem& OutItem) override;

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UResourceInputPort> ResourceInputPort;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY(EditDefaultsOnly, Category = "Miner")
	float MiningSpeed = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Miner")
	int AmountPerMineTick = 3;

private:
	EMineState CurrentState;

	void OnMineTick();

	void StartMining() const;
	void StopMining() const;

	FTimerHandle MiningTimer;

	UPROPERTY()
	TObjectPtr<UResourceAsset> CurrentResource;
	int CurrentPurity;
};
