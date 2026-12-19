// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Resources/ItemData.h"
#include "ConveyorItem.generated.h"

USTRUCT(BlueprintType)
struct FConveyorItem
{
	GENERATED_BODY();

	UPROPERTY()
	FPrimaryAssetId ItemDataID;

	UPROPERTY() TObjectPtr<const UItemData> ItemData = nullptr;

	float Distance = 0;

	int32 InstanceIdx = INDEX_NONE;
};
 