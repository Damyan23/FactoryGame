// Fill out your copyright notice in the Description page of Project Settings.


#include "Machines/BuildableProcessor.h"
#include "Engine/AssetManager.h"

bool ABuildableProcessor::TryImportItem(const FConveyorItem& Item)
{
	if (Inventory->TryInput(Item.ItemData, 1))
		return true;

	UE_LOG(LogTemp, Warning, TEXT("Return false on try input in the processor"));

	return false;
}

bool ABuildableProcessor::CanWork() const
{
	return IsValid(ProcessingRecipe) && HasInputsFor(ProcessingRecipe) && HasRoomForOutputs(ProcessingRecipe);
}

void ABuildableProcessor::DoWorkCycle()
{
	Super::DoWorkCycle();

	if (!IsValid(Inventory) || !IsValid(ProcessingRecipe)) return;

	for (int i = 0; i < ProcessingRecipe->Inputs.Num(); i++)
	{
		Inventory->ConsumeItem(ProcessingRecipe->Inputs[i].ItemData, ProcessingRecipe->Inputs[i].Amount);
	}

	for (int i = 0; i < ProcessingRecipe->Outputs.Num(); i++)
	{
		Inventory->StageOutput(ProcessingRecipe->Outputs[i].ItemData, ProcessingRecipe->Outputs[i].Amount);
	}
}

bool ABuildableProcessor::HasInputsFor(const URecipeData* Recipe) const
{
	for (int i = 0; i < Recipe->Inputs.Num(); i++)
	{
		FItemAmount Input = Recipe->Inputs[i];
		if (Inventory->GetItemCount(Input.ItemData) < Input.Amount)
			return false;
	}

	return true;
}

bool ABuildableProcessor::HasRoomForOutputs(const URecipeData* Recipe) const
{
	for (int i = 0; i < Recipe->Outputs.Num(); i++)
	{
		FItemAmount Output = Recipe->Outputs[i];
		if (!Inventory->HasRoomFor(Output.ItemData, ESlotRole::Output, Output.Amount))
			return false;
	}

	return true;
}

