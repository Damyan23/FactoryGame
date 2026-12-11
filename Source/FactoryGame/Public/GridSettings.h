// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GridSettings.generated.h"

/**
 * 
 */
UCLASS(config=Game, DefaultConfig)
class FACTORYGAME_API UGridSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UGridSettings(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(Config, EditAnywhere, Category = "Grid")
	float CellSize = 200.f;
	UPROPERTY(Config, EditAnywhere, Category = "Grid")
	float CellOffset = 100.f;
};
