// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "InteractionMode.h"
#include "Components/ActorComponent.h"
#include "InteractionModeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractionModeChanged, EInteractionMode, OldMode, EInteractionMode, NewMode);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSlotSelected, const int32, Value);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FACTORYGAME_API UInteractionModeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> BuildSelectAction;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> DemolishEnterAction;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> StateExitAction;

public:	
	// Sets default values for this component's properties
	UInteractionModeComponent();

	void SetupInput(UEnhancedInputComponent* InputComponent);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE enum EInteractionMode GetMode() const { return CurrentInteractionMode;  }

	UPROPERTY(BlueprintAssignable) 
	FOnInteractionModeChanged OnModeChanged;

	UPROPERTY(BlueprintAssignable)
	FOnSlotSelected OnSlotSelected;
private:
	void ResetToDefaultState();

	UFUNCTION(BlueprintCallable)
	void SetMode(const EInteractionMode NewMode);

	UFUNCTION()
	void SlotSelected(const FInputActionValue& Value);

	UFUNCTION()
	void OnDemolishMode();

private:
	EInteractionMode CurrentInteractionMode;
	EInteractionMode OldInteractionMode;
};
