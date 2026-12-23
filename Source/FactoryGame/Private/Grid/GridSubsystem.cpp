// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridSubsystem.h"

void UGridSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const UGridSettings* GridSettings = GetDefault<UGridSettings>();

	CellSize = GridSettings->CellSize;
	CellOffset = GridSettings->CellOffset;
}

FIntPoint UGridSubsystem::WorldToCell(const FVector& WorldPosition) const
{
	int32 GridX = FMath::FloorToInt((WorldPosition.X + CellOffset) / CellSize);
	int32 GridY = FMath::FloorToInt((WorldPosition.Y + CellOffset) / CellSize);

	return FIntPoint(GridX, GridY);
}

FVector UGridSubsystem::CellToWorld(const FIntPoint& GridPosition) const
{
	float WorldX = GridPosition.X * CellSize + CellSize / 2 - CellOffset;
	float WorldY = GridPosition.Y * CellSize + CellSize / 2 - CellOffset;

	return FVector(WorldX, WorldY, 0);
}

FVector UGridSubsystem::SnapToGrid(const FVector& WorldPosition) const
{
	return CellToWorld(WorldToCell(WorldPosition));
}

TArray<FIntPoint> UGridSubsystem::GetFootprintCells(const FIntPoint& AnchorCellPosition, EGridDirection Direction, FIntPoint Size) const
{
	Size = GetRotatedSize(Direction, Size);

	TArray<FIntPoint> FootprintCells; 
	for (int32 x = 0; x < Size.X; x ++)
	{
		for (int32 y = 0; y < Size.Y; y++)
		{
			FootprintCells.Add(AnchorCellPosition + FIntPoint(x, y));
		}
	}

	return FootprintCells;
}

FVector UGridSubsystem::GetFootprintCenter(const FIntPoint& Anchor, EGridDirection Direction,
	const FIntPoint& Size) const
{
	const FIntPoint Rotated = GetRotatedSize(Direction, Size);
	FVector Center = CellToWorld(Anchor);
	Center.X += (Rotated.X - 1) * CellSize / 2.f;
	Center.Y += (Rotated.Y - 1) * CellSize / 2.f;
	return Center;
}

FIntPoint UGridSubsystem::GetRotatedSize(const EGridDirection Direction, const FIntPoint& Size) const
{
	if (Direction == EGridDirection::East || Direction == EGridDirection::West)
		return FIntPoint(Size.Y, Size.X);
	
	return Size;
}

bool UGridSubsystem::IsAreaFree(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size) const
{
	TArray<FIntPoint> FootprintCells = GetFootprintCells(AnchorCellPosition, Direction, Size);
	for (FIntPoint& Point : FootprintCells)
	{
		const TObjectPtr<AFactoryBuildable>* Found = OccupiedCells.Find(Point);
		if (Found && *Found) return false;
	}

	return true;
}

bool UGridSubsystem::OccupyWithMachine(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size, AFactoryBuildable* Machine)
{
	if (!IsAreaFree(AnchorCellPosition, Direction, Size)) return false;

	TArray<FIntPoint> FootprintCells = GetFootprintCells(AnchorCellPosition, Direction, Size);
	
	for (FIntPoint& Point : FootprintCells)
	{
		OccupiedCells.Add(Point, Machine);
	}

	Machine->OccupiedCells = FootprintCells;

	return true;
}

bool UGridSubsystem::OccupyWithOreNode(const FIntPoint& AnchorCellPosition, EGridDirection Direction, const FIntPoint& Size,
	AResourceNode* OreNode)
{
	if (CellsWithResource[AnchorCellPosition] == OreNode) return false;

	CellsWithResource[AnchorCellPosition] = OreNode;
	return true;
}

void UGridSubsystem::Free(const TArray<FIntPoint>& MachineFootprintCells)
{
	for (const FIntPoint& Cell : MachineFootprintCells)
	{
		OccupiedCells.Remove(Cell);
	}
}

