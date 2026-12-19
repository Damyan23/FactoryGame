// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryBuildable.h"
#include "Resources/ItemData.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "BuildableConveyor.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableConveyor : public AFactoryBuildable
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	bool HasRoomAtStart();

	virtual bool TryImportItem(const FConveyorItem& Item) override;

	float GetEntranceClearance() const;

protected:
	UPROPERTY(EditDefaultsOnly)
	float ConveyorSpeed = 5.f;

	UPROPERTY(EditDefaultsOnly)
	float MinSpacing = 30.f;

	UPROPERTY(EditAnywhere)
	bool bDebugSpawnItems = false;
private:
	TArray<FConveyorItem> Items;

	float ConveyorLength;
	void MoveItems(float DeltaSeconds);

	UPROPERTY() TMap<const UItemData*, UInstancedStaticMeshComponent*> ItemISMs;
	TMap<const UItemData*, TArray<int32>> FreeIndices;

	UInstancedStaticMeshComponent* GetISM(const UItemData* Item);
	int32 AcquireInstance(const FConveyorItem& Item, const FTransform& T);
	void ReleaseInstance(const UItemData* Item, int32 Idx);
	FTransform GetItemTransform(float Distance) const;
};
