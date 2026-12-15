// Fill out your copyright notice in the Description page of Project Settings.


#include "Resources/ResourceNodeSpawner.h"

#include "Grid/GridSubsystem.h"

// Sets default values
AResourceNodeSpawner::AResourceNodeSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AResourceNodeSpawner::BeginPlay()
{
	Super::BeginPlay();
	
	UGridSubsystem* GridSubsystem = GetWorld()->GetSubsystem<UGridSubsystem>();
	if (!IsValid(GridSubsystem)) return;
	
	FIntPoint CellPosition = GridSubsystem->WorldToCell(this->GetActorLocation());
	FVector CellWorldPosition = GridSubsystem->SnapToGrid(this->GetActorLocation());

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AResourceNode* NodeSpawned = GetWorld()->SpawnActor<AResourceNode>(ResourceToSpawn, CellWorldPosition, FRotator::ZeroRotator, SpawnParameters);

	//GridSubsystem->OccupyWithOreNode(CellPosition, EGridDirection::East, { 1, 1 }, NodeSpawned);

}

// Called every frame
void AResourceNodeSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

