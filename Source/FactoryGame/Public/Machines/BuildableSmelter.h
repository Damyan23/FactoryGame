// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/BuildableMachine.h"
#include "Resources/RecipeData.h"
#include "BuildableSmelter.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableSmelter : public ABuildableMachine
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TArray<TObjectPtr<URecipeData>> ProcessingRecipes;


	virtual bool TryImportItem(const FConveyorItem& Item) override;
	virtual bool TryOutputItem(FConveyorItem& OutItem) override;

	virtual bool CanWork() const override;
	
	virtual void DoWorkCycle() override;
private:
	bool HasInputsFor(const URecipeData* Recipe) const;
	bool HasRoomForOutputs(const URecipeData* Recipe) const;
	URecipeData* FindRunnableRecipe() const;

	UPROPERTY()
	URecipeData* CurrentRecipe;
};
