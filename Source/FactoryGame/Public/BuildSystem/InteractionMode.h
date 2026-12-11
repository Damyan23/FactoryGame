// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "InteractionMode.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EInteractionMode : uint8
{
	Default,
	Build,
	Demolish
};
