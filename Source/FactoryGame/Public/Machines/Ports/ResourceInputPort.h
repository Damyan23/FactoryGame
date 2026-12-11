// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "ResourceInputPort.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API UResourceInputPort : public UFactoryPortComponent
{
	GENERATED_BODY()
	
public:
	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const override;
};
