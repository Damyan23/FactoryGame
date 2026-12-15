// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "Conveyors/ConveyorItem.h"
#include "FactoryPortComponent.generated.h"

UCLASS(Abstract, ClassGroup = (Factory), meta = (BlueprintSpawnableComponent))
class FACTORYGAME_API UFactoryPortComponent : public USphereComponent
{
	GENERATED_BODY()
public:
	UFactoryPortComponent();

	virtual void BeginPlay() override;

	TWeakObjectPtr<UFactoryPortComponent> GetConnectedPort() const { return ConnectedPort; } 

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Ports")
	TWeakObjectPtr<UFactoryPortComponent> ConnectedPort;


	void TryAutoConnect();

	UFUNCTION()
	void Connect(UFactoryPortComponent* Other);
	void Disconnect();

	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const;

private:
	
	/**
	 * A variable for how big we want the sphere, representing the port to be. For now keep 5 as ports align perfectly 
	 * and we dont need to check for overlaps far away from the port
	 */
	float PortRadius = 5;
};
