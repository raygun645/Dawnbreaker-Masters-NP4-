// Fill out your copyright notice in the Description page of Project Settings.


#include "PassiveItemBase.h"

APassiveItemBase::APassiveItemBase()
{
	// each item has a mesh and a tag for interaction purposes
	ItemStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Item Mesh"));
	ItemStaticMesh->SetupAttachment(RootComponent);
	
	ItemStatBlock = CreateDefaultSubobject<UWidgetComponent>(TEXT("Item Stat Block"));
	ItemStatBlock->SetupAttachment(ItemStaticMesh);
	
	Tags.Add("Passive");
}

void APassiveItemBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Overlap visibility for item stat block
	OnActorBeginOverlap.AddDynamic(this, &APassiveItemBase::OnActorOverlap);
	OnActorEndOverlap.AddDynamic(this, &APassiveItemBase::OnActorStopOverlap);
}

void APassiveItemBase::OnPassiveCollection()
{
	// hide item
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorTickEnabled(false);
}

void APassiveItemBase::OnActorOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	ItemStatBlock->SetVisibility(true, true);
}

void APassiveItemBase::OnActorStopOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	ItemStatBlock->SetVisibility(false, false);
}
