// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/BuildableMachine.h"
#include "Resources/RecipeData.h"
#include "BuildableProcessor.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API ABuildableProcessor : public ABuildableMachine
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<URecipeData> ProcessingRecipe;

	virtual bool TryImportItem(const FConveyorItem& Item) override;

	virtual bool CanWork() const override;

	virtual void DoWorkCycle() override;
private:
	bool HasInputsFor(const URecipeData* Recipe) const;
	bool HasRoomForOutputs(const URecipeData* Recipe) const;
};
