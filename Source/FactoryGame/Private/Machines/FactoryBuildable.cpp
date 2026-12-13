// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/FactoryBuildable.h"

#include "Machines/FactoryPortComponent.h"

// Sets default values
AFactoryBuildable::AFactoryBuildable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
}

bool AFactoryBuildable::ImportItem(FConveyorItem Item)
{
	return false;
}

bool AFactoryBuildable::OutputItem(FConveyorItem Item)
{
	return false;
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

void AFactoryBuildable::CollectPorts()
{
	InputPorts.Reset();
	OutputPorts.Reset();

	TInlineComponentArray<UInputPort*> InPorts;
	GetComponents(InPorts);
	ForEachComponent<UInputPort>(false, [this](UInputPort* Port)
	{
		InputPorts.Add(Port);
		Port->OnTryReceiveItem.BindUObject(this, &AFactoryBuildable::HandelTryReceive);
	});
	
	TInlineComponentArray<UOutputPort*> OutPorts;
	GetComponents(OutPorts);
	ForEachComponent<UOutputPort>(false, [this](UOutputPort* Port) { OutputPorts.Add(Port); });
}

bool AFactoryBuildable::HandelTryReceive(FConveyorItem Item)
{
	UE_LOG(LogTemp, Warning, TEXT("Goes into handle try receive"));

	return ImportItem(Item);
}

