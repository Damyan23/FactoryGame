// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/FactoryBuildable.h"

#include "Grid/GridSubsystem.h"
#include "Machines/FactoryPortComponent.h"

// Sets default values
AFactoryBuildable::	AFactoryBuildable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
}



void AFactoryBuildable::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

// Called when the game starts or when spawned
void AFactoryBuildable::BeginPlay()
{
	Super::BeginPlay();

	CollectPorts();
}

// Called every frame
void AFactoryBuildable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFactoryBuildable::Demolish()
{
	OnDemolish();

	if (UGridSubsystem* Grid = GetWorld()->GetSubsystem<UGridSubsystem>())
		Grid->Free(OccupiedCells);

	Destroy();
}

void AFactoryBuildable::OnDemolish()
{
	for (UInputPort* Port : InputPorts)
		Port->Disconnect();

	for (UOutputPort* Port : OutputPorts)
		Port->Disconnect();
}

void AFactoryBuildable::CollectPorts()
{
	InputPorts.Reset();
	OutputPorts.Reset();

	TInlineComponentArray<UInputPort*> InPorts;
	GetComponents(InPorts);
	ForEachComponent<UInputPort>(false, [this](UInputPort* Port)
	{
		InputPorts.Add(Port);
		Port->OnTryReceiveItem.BindUObject(this, &AFactoryBuildable::TryImportItem);
	});
	
	TInlineComponentArray<UOutputPort*> OutPorts;
	GetComponents(OutPorts);
	ForEachComponent<UOutputPort>(false, [this](UOutputPort* Port)
	{
		OutputPorts.Add(Port);
		Port->OnGrabRequest.BindUObject(this, &AFactoryBuildable::TryOutputItem);
	});
}


bool AFactoryBuildable::TryImportItem(const FConveyorItem& Item)
{
	return false;
}

bool AFactoryBuildable::TryOutputItem(FConveyorItem& OutItem, const UOutputPort* Port)
{
	return false;
}

