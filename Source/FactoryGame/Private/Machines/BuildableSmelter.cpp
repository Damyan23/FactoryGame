// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableSmelter.h"

#include "Engine/AssetManager.h"

bool ABuildableSmelter::TryImportItem(const FConveyorItem& Item)
{
	UItemData* ItemData = UAssetManager::Get().GetPrimaryAssetObject<UItemData>(Item.ItemDataID);

	UE_LOG(LogTemp, Warning, TEXT("Goes into try import"));

	if (Inventory->TryInput(ItemData, 1))
		return true;
	
	return false;
}

bool ABuildableSmelter::CanWork() const
{
	return FindRunnableRecipe() != nullptr;
}

void ABuildableSmelter::DoWorkCycle()
{
	Super::DoWorkCycle();

	CurrentRecipe = FindRunnableRecipe();
	
	if (!IsValid(Inventory)) return;
	
	for (int i = 0; i < CurrentRecipe->Inputs.Num(); i++)
	{
		Inventory->ConsumeItem(CurrentRecipe->Inputs[i].ItemData);
	}

	for (int i = 0; i < CurrentRecipe->Outputs.Num(); i++)
	{
		Inventory->StageOutput(CurrentRecipe->Outputs[i].ItemData);
	}
}

bool ABuildableSmelter::HasInputsFor(const URecipeData* Recipe) const
{
	for (int i = 0; i < Recipe->Inputs.Num(); i++)
	{
		FItemAmount Input = Recipe->Inputs[i];
		if (Inventory->HasRoomFor(Input.ItemData, ESlotRole::Input))
			return true;
	}

	return false;
}

bool ABuildableSmelter::HasRoomForOutputs(const URecipeData* Recipe) const
{
	for (int i = 0; i < Recipe->Outputs.Num(); i++)
	{
		FItemAmount Output = Recipe->Outputs[i];
		if (Inventory->HasRoomFor(Output.ItemData, ESlotRole::Output))
			return true;
	}

	return false;
}

URecipeData* ABuildableSmelter::FindRunnableRecipe() const
{
	if (!IsValid(Inventory)) return nullptr;

	for (int i = 0; i < ProcessingRecipes.Num(); i++)
	{
		URecipeData* Recipe = ProcessingRecipes[i];
		if (HasInputsFor(Recipe) && HasRoomForOutputs(Recipe))
			return Recipe;
		
	}

	return nullptr;
}
