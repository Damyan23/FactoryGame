// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Machines/FactoryBuildable.h"
#include "MachineData.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API UMachineData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	FName Name;

	UPROPERTY(EditDefaultsOnly) 
	TSoftClassPtr<AFactoryBuildable> BuildingClass;

	UPROPERTY(EditDefaultsOnly)
	FIntPoint Size;
};
