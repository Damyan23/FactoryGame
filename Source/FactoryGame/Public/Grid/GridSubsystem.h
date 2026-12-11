// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GridSettings.h"
#include "BuildSystem/GridDirection.h"
#include "Machines/FactoryBuildable.h"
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

	FIntPoint GetRotatedSize(const EGridDirection Direction, const FIntPoint& Size) const;

	UFUNCTION(BlueprintCallable)
	bool IsAreaFree(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size) const;
	UFUNCTION(BlueprintCallable)
	bool Occupy(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size, AFactoryBuildable* Machine);
	UFUNCTION(BlueprintCallable)
	void Free(FIntPoint GridPosition);
	

protected:
	TMap<FIntPoint, TObjectPtr<AFactoryBuildable>> OccupiedCells;

private:
	float CellSize = 0;
	float CellOffset = 0;
};
