// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildSystem/BuildPreview.h"

#include "Components/ArrowComponent.h"

// Sets default values
ABuildPreview::ABuildPreview()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	Mesh->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);

	Mesh->CastShadow = 0;

	Arrow = CreateDefaultSubobject<UArrowComponent>("Arrow");
	Arrow->SetupAttachment(Mesh);
	Arrow->SetHiddenInGame(false);
	Arrow->ArrowSize = 1.5f;
}


void ABuildPreview::SetPreviewMesh(UStaticMesh* PreviewMesh, const FTransform& RelativeTransform)
{
	Mesh->SetStaticMesh(PreviewMesh);

	Mesh->EmptyOverrideMaterials();
	PreviewMaterials.Reset();
	for (int32 i = 0; i < Mesh->GetNumMaterials(); ++i)
	{
		UMaterialInstanceDynamic* MID = Mesh->CreateDynamicMaterialInstance(i);

		if (!MID) continue;
		PreviewMaterials.Add(MID);
		MID->SetScalarParameterValue("PreviewOpacity", 0.8f);
	}
}

void ABuildPreview::ResetPreviewMesh()
{
	Mesh->SetStaticMesh(nullptr);
	Mesh->EmptyOverrideMaterials();
	PreviewMaterials.Reset();
	SetActorRotation(FRotator::ZeroRotator);
}

void ABuildPreview::SetPreviewValid()
{
	for (int i = 0; i < Mesh->GetNumMaterials(); i++)
	{
		PreviewMaterials[i]->SetScalarParameterValue("TintAmount", 0);
	}
}

void ABuildPreview::SetPreviewInvalid()
{
	for (int i = 0; i < Mesh->GetNumMaterials(); i++)
	{
		PreviewMaterials[i]->SetScalarParameterValue("TintAmount", 1);
	}
}

