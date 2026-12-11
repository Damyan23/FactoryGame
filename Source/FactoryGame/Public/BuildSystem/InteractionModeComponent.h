// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "InteractionMode.h"
#include "Components/ActorComponent.h"
#include "InteractionModeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractionModeChanged, EInteractionMode, OldMode, EInteractionMode, NewMode);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FACTORYGAME_API UInteractionModeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInputAction* StateExitAction;

public:	
	// Sets default values for this component's properties
	UInteractionModeComponent();

	void SetupInput(UEnhancedInputComponent* InputComponent);

public:
	UFUNCTION(BlueprintCallable)
	void SetMode(const EInteractionMode NewMode);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE enum EInteractionMode GetMode() const { return CurrentInteractionMode;  }

	UPROPERTY(BlueprintAssignable) 
	FOnInteractionModeChanged OnModeChanged;
private:
	void ResetToDefaultState();
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	EInteractionMode CurrentInteractionMode;
	EInteractionMode OldInteractionMode;
};
