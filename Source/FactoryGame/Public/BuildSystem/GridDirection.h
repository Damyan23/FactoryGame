// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "GridDirection.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum EGridDirection : uint8
{
	North,
	East,
	South,
	West,
	Count UMETA(Hidden)
};
