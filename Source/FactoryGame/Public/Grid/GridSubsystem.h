// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GridSettings.h"
#include "BuildSystem/GridDirection.h"
#include "Machines/FactoryBuildable.h"
#include "Resources/ResourceNode.h"
#include "Subsystems/Subsystem.h"
#include "GridSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API UGridSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FIntPoint WorldToCell(const FVector& WorldPosition) const;
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FVector CellToWorld(const FIntPoint& GridPosition) const;
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FVector SnapToGrid(const FVector& WorldPosition) const;

	UFUNCTION(BlueprintCallable)
	TArray<FIntPoint> GetFootprintCells(const FIntPoint& AnchorCellPosition, const EGridDirection Direction, FIntPoint Size) const;
	UFUNCTION()
	FVector GetFootprintCenter(const FIntPoint& Anchor, EGridDirection Direction, const FIntPoint& Size) const;

	FIntPoint GetRotatedSize(const EGridDirection Direction, const FIntPoint& Size) const;

	UFUNCTION(BlueprintCallable)
	bool IsAreaFree(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size) const;
	UFUNCTION(BlueprintCallable)
	bool OccupyWithMachine(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size, AFactoryBuildable* Machine);
	UFUNCTION(BlueprintCallable)
	bool OccupyWithOreNode(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size, AResourceNode* OreNode);
	UFUNCTION(BlueprintCallable)
	void Free(const TArray<FIntPoint>& MachineFootprintCells);
	

protected:
	TMap<FIntPoint, TObjectPtr<AFactoryBuildable>> OccupiedCells;
	TMap<FIntPoint, TObjectPtr<AResourceNode>> CellsWithResource;

private:
	float CellSize = 0;
	float CellOffset = 0;
};
