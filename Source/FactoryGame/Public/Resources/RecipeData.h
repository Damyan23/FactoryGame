// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemData.h"
#include "Engine/DataAsset.h"
#include "RecipeData.generated.h"

USTRUCT(BlueprintType)
struct FItemAmount
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UItemData> ItemData;

	UPROPERTY(EditDefaultsOnly)
	int Amount;
};

/**
 * 
 */
UCLASS()
class FACTORYGAME_API URecipeData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TArray<FItemAmount> Inputs;

	UPROPERTY(EditDefaultsOnly)
	TArray<FItemAmount> Outputs;
};
