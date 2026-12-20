// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemData.h"
#include "GameFramework/Actor.h"
#include "Machines/Ports/ResourcePort.h"
#include "ResourceNode.generated.h"

UCLASS()
class FACTORYGAME_API AResourceNode : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AResourceNode();

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UItemData> ResourceItem;

	UPROPERTY(EditAnywhere)
	int Purity = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> ParticleTexture;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UResourcePort> ResourcePort;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
