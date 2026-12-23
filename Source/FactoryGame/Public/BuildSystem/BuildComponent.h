// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BuildPreview.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InteractionModeComponent.h"
#include "InteractionModeHandler.h"
#include "Components/ActorComponent.h"
#include "Grid/GridSubsystem.h"
#include "Machines/Data/MachineData.h"
#include "BuildComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), BlueprintType, Blueprintable)
class FACTORYGAME_API UBuildComponent : public UInteractionModeHandler
{
	GENERATED_BODY()

protected:
	/** Build Rotate Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildRotateAction;

	/** Build Confirm Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildConfirmAction;

private:
	FEnhancedInputActionValueBinding* BuildSelectActionBinding;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	UBuildComponent();

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void SetupInput(UEnhancedInputComponent* InputComponent) override;

	UPROPERTY(EditDefaultsOnly)
	TArray<TSoftObjectPtr<UMachineData>> MachinesData;

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnSelectSlot(const int32 Index);

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnRotateBuilding(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnDeselectBuilding();

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnConfirmBuilding();

protected:
	virtual void ExitInteractionMode() override;

private:
	void SpawnBuildingPreview(TSubclassOf<AFactoryBuildable> MachineClass);
	void UpdateMachinePreviewPosition();

	UPROPERTY()
	TObjectPtr<ABuildPreview> CurrentMachinePreview;
	UPROPERTY()
	TObjectPtr<UMachineData> CurrentMachineDataAsset;

	EGridDirection CurrentDirection = EGridDirection::North;
};
