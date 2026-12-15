// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ResourceAsset.h"
#include "ResourceNode.h"
#include "GameFramework/Actor.h"
#include "ResourceNodeSpawner.generated.h"

UCLASS()
class FACTORYGAME_API AResourceNodeSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AResourceNodeSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AResourceNode> ResourceToSpawn;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
