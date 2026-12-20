// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InventoryComponent.h"
#include "Machines/FactoryBuildable.h"
#include "BuildableMachine.generated.h"

UENUM()
enum class EMachineState : uint8 { Working, Idle };

/**
 * Base for every machine that has an inventory and runs on a work cycle.
 * Subclasses override CanWork() and DoWorkCycle().
 */
UCLASS(Abstract)
class FACTORYGAME_API ABuildableMachine : public AFactoryBuildable
{
	GENERATED_BODY()
	
public:
	ABuildableMachine();

	virtual void BeginPlay() override;

	virtual bool TryOutputItem(FConveyorItem& OutItem, const UOutputPort* Port) override;

	void HandleInventoryChanged();
	void UpdateWorkingState(const EMachineState NewState);

	UFUNCTION(BlueprintImplementableEvent)
	void OnMachineStateChanged(EMachineState NewState);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UInventoryComponent> Inventory;

	// Seconds between work cycles
	UPROPERTY(EditDefaultsOnly, Category = "Machine")
	float WorkInterval = 0.5f;

	// Checked every time the inventory changes. Return false to go idle.
	virtual bool CanWork() const;

	// One cycle of work, called by the work timer while the machine is working
	virtual void DoWorkCycle();

	virtual void StartWorking() const;
	virtual void StopWorking() const;

	EMachineState GetCurrentState() const { return CurrentState; }

private:
	EMachineState CurrentState = EMachineState::Idle;

	void OnWorkTick();

	FTimerHandle WorkTimer;
};
