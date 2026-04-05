// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemGeneratorV2.h"


// Sets default values
AItemGeneratorV2::AItemGeneratorV2()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    
	ItemMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	ItemMeshComponent->SetupAttachment(RootComponent);
	SetActorEnableCollision(true);

	Tags.Add(TEXT("Item"));
}

// Called when the game starts or when spawned
void AItemGeneratorV2::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItemGeneratorV2::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	GenerateItemMesh();

	FItemStatsV2 combinedStats = GetItemStats();
	Stats = combinedStats;
}

void AItemGeneratorV2::GenerateItemMesh()
{
	if (ItemMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, ItemMeshes.Num() - 1);
		ItemMeshComponent->SetStaticMesh(ItemMeshes[RandomIndex]);
	}
}

FItemStatsV2 AItemGeneratorV2::GetItemStats() const
{
	FItemStatsV2 FinalStats;

	if (ItemMeshComponent && ItemMeshComponent->GetStaticMesh() && ItemStatsMap.Contains(ItemMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + ItemStatsMap[ItemMeshComponent->GetStaticMesh()];		
	}

	//get a random item type from the enum using the MAX - 1
	int32 RandomIndex = FMath::RandRange(0, static_cast<int32>(EItemTypeV2::MAX) - 1); 
	FinalStats.ItemType = static_cast<EItemTypeV2>(RandomIndex);
	
	switch (FinalStats.ItemType)
	{
	case EItemTypeV2::Treasure: //Is a Treasure, no heals to add
		FinalStats.HealablesToAdd = 0.0f;
		break;
	case EItemTypeV2::Healable: //Is a healable, not worth anything
		FinalStats.Value = 0.0f;
		break;
	default:
		break;
	}
	
	return FinalStats;
}

