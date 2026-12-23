// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Actor.h"
#include "BuildPreview.generated.h"

UCLASS()
class FACTORYGAME_API ABuildPreview : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABuildPreview();

	UPROPERTY(Transient)
	TObjectPtr<UArrowComponent> Arrow;

public:	
	void SetPreviewMesh(UStaticMesh* PreviewMesh, const FTransform& RelativeTransform);
	void ResetPreviewMesh();
	void SetPreviewValid();
	void SetPreviewInvalid();

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY()
	TArray<UMaterialInstanceDynamic*> PreviewMaterials;


};
