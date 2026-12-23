// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InteractionModeComponent.h"
#include "InteractionModeHandler.h"
#include "Components/ActorComponent.h"
#include "DemolishComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FACTORYGAME_API	UDemolishComponent : public UInteractionModeHandler
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDemolishComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void SetupInput(UEnhancedInputComponent* InputComponent) override;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> DemolishAction;

protected:
	UPROPERTY(EditDefaultsOnly)
	float DemolishHoldTime = 1.f;

	UPROPERTY(EditDefaultsOnly)
	float DemolishRange = 1000;
private:
	void OnDemolishPressed();
	void OnDemolishReleased();

	bool bIsHolding = false;
	float HoldTime = 0;

	AFactoryBuildable* GetTargetedBuildable();
	UPROPERTY()
	TObjectPtr<AFactoryBuildable> CurrentTarget;
};
