// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ConveyorItem.generated.h"

USTRUCT(BlueprintType)
struct FConveyorItem
{
	GENERATED_BODY();

	UPROPERTY()
	FPrimaryAssetId ItemDataID;

	float Distance = 0;
};
 