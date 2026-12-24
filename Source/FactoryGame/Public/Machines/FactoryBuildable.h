// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Conveyors/ConveyorItem.h"
#include "GameFramework/Actor.h"
#include "Ports/InputPort.h"
#include "Ports/OutputPort.h"
#include "FactoryBuildable.generated.h"

class UFactoryPortComponent;

UCLASS(Abstract)
class AFactoryBuildable : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFactoryBuildable();

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	TArray<FIntPoint> OccupiedCells;
protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual bool TryImportItem(const FConveyorItem& Item);
	virtual bool TryOutputItem(FConveyorItem& OutItem, const UOutputPort* Port);

	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<UInputPort>> InputPorts;

	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<UOutputPort>> OutputPorts;


	UPROPERTY(EditDefaultsOnly)
	float DissolveTime = 1.5f;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetTargeted(bool bTargeted);

	void Demolish();

protected:
	virtual void FinishDemolish();

private:
	void CollectPorts();

	void SetMaterialScalar(FName Parameter, float Value);
	void UpdateDissolve(float DeltaTime);

	bool bIsDemolishing = false;
	float DissolveProgress = 0;
};
