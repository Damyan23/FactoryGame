// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryBuildable.h"
#include "Ports/ResourceInputPort.h"
#include "BuildableMiner.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableMiner : public AFactoryBuildable
{
	GENERATED_BODY()
	
public:
	ABuildableMiner();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UResourceInputPort> ResourceInputPort;
};
