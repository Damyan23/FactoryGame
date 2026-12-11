// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BuildPreview.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InteractionMode.h"
#include "InteractionModeComponent.h"
#include "Components/ActorComponent.h"
#include "Grid/GridSubsystem.h"
#include "Machines/Data/MachineData.h"
#include "BuildComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), BlueprintType, Blueprintable)
class FACTORYGAME_API UBuildComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* BuildingMappingContext;

	/** Build Select Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildSelectAction;

	/** Build Rotate Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildRotateAction;

	/** Build Deselect Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildDeselectAction;

	/** Build Confirm Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BuildConfirmAction;

private:
	FEnhancedInputActionValueBinding* BuildSelectActionBinding;

public:	
	// Sets default values for this component's properties
	UBuildComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetupInput(UEnhancedInputComponent* InputComponent);

	UPROPERTY(EditDefaultsOnly)
	TArray<TSoftObjectPtr<UMachineData>> MachinesData;
	
	UFUNCTION()
	void HandleModeChanged(EInteractionMode OldMode, EInteractionMode NewMode);

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnSelectSlot(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnRotateBuilding(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnDeselectBuilding();

	UFUNCTION(BlueprintCallable, Category = Character)
	void OnConfirmBuilding();

private:
	void EnterBuildingState();
	void ExitBuildingState();
	void SpawnBuildingPreview(TSubclassOf<AFactoryBuildable> MachineClass);
	void UpdateMachinePreviewPosition();
	FVector GetMousePosition() const;

	UPROPERTY()
	TObjectPtr<APlayerController> PlayerController;

	UPROPERTY()
	TObjectPtr<UInteractionModeComponent> InteractionModeComponent;

	UPROPERTY()
	TObjectPtr<UGridSubsystem> GridSubsystem;


	UPROPERTY()
	TObjectPtr<ABuildPreview> CurrentMachinePreview;
	UPROPERTY()
	TObjectPtr<UMachineData> CurrentMachineDataAsset;

	EGridDirection CurrentDirection = EGridDirection::North;
};
