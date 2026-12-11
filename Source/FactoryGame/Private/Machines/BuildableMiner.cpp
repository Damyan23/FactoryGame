// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableMiner.h"

ABuildableMiner::ABuildableMiner()
{
	ResourceInputPort = CreateDefaultSubobject<UResourceInputPort>("ResourceInputPort");

	ResourceInputPort->SetupAttachment(Mesh);
}
