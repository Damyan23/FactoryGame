// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/ResourceInputPort.h"

#include "Machines/Ports/ResourcePort.h"

bool UResourceInputPort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UResourcePort>();
}
