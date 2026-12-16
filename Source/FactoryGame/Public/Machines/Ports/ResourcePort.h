// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Machines/FactoryPortComponent.h"
#include "Resources/ItemData.h"
#include "ResourcePort.generated.h"

/**
 * 
 */
UCLASS()
class FACTORYGAME_API UResourcePort : public UFactoryPortComponent
{
	GENERATED_BODY()

public:
	virtual bool CanConnectTo(const UFactoryPortComponent* Other) const override;

	UPROPERTY(VisibleAnywhere) 
	TObjectPtr<UItemData> ResourceItem;

	UPROPERTY(VisibleAnywhere)
	int32 Purity = 1;
};
