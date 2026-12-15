// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Machines/FactoryPortComponent.h"

UFactoryPortComponent::UFactoryPortComponent()
{
	SetCollisionProfileName(TEXT("FactoryPort"));
	SetGenerateOverlapEvents(true);
}

void UFactoryPortComponent::BeginPlay()
{
	Super::BeginPlay();
	
	SetSphereRadius(PortRadius, true);

	TryAutoConnect();
}

void UFactoryPortComponent::TryAutoConnect()
{
	TArray<UPrimitiveComponent*> OverlappingPortComponents;
	GetOverlappingComponents(OverlappingPortComponents);

	UE_LOG(LogTemp, Warning, TEXT("Tries to autoconnect"));
	UE_LOG(LogTemp, Warning, TEXT("Number of components overlapping: %i"), OverlappingPortComponents.Num());

	for (const auto& Component : OverlappingPortComponents)
	{
		UE_LOG(LogTemp, Warning, TEXT("Component looping over: %s"), *Component->GetName());

		UFactoryPortComponent* Port = Cast<UFactoryPortComponent>(Component);
		if (Port && CanConnectTo(Port) && !ConnectedPort.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("Bound on %s owner %s"), *Port->GetName(), *GetName());
			Connect(Port);
		}
			

		
	}
}

void UFactoryPortComponent::Connect(UFactoryPortComponent* Other)
{
	ConnectedPort = Other;
	Other->TryAutoConnect();

	

	UE_LOG(LogTemp, Warning, TEXT("Port is connected"));
}

void UFactoryPortComponent::Disconnect()
{
}

bool UFactoryPortComponent::CanConnectTo(const UFactoryPortComponent* Other) const
{
	return false;
}
