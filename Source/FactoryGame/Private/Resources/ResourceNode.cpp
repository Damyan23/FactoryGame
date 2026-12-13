// Fill out your copyright notice in the Description page of Project Settings.


#include "Resources/ResourceNode.h"

// Sets default values
AResourceNode::AResourceNode()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");

	ResourcePort = CreateDefaultSubobject<UResourcePort>("ResourcePort");

	ResourcePort->SetupAttachment(Mesh);
}

// Called when the game starts or when spawned
void AResourceNode::BeginPlay()
{
	Super::BeginPlay();

	ResourcePort->ResourceItem = this->ResourceItem;
	ResourcePort->Purity = this->Purity;
}

// Called every frame
void AResourceNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

