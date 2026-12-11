// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/Ports/ResourcePort.h"

#include "Machines/Ports/ResourceInputPort.h"

bool UResourcePort::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return Other && Other->IsA<UResourceInputPort>();
}
