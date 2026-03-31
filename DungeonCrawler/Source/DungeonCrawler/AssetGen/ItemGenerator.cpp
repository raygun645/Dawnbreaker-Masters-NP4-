// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemGenerator.h"


// Sets default values
AItemGenerator::AItemGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	//generic root
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    
	ItemMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ItemMesh"));
	ItemMeshComponent->SetupAttachment(RootComponent);
	SetActorEnableCollision(true);

	Tags.Add(TEXT("Item"));
}

// Called when the game starts or when spawned
void AItemGenerator::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItemGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	GenerateItemMesh();

	FItemStats combinedStats = GetItemStats();
	Stats = combinedStats;
}

void AItemGenerator::GenerateItemMesh()
{
	//same thing we did with enemies
	if (ItemMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, ItemMeshes.Num() - 1);
		ItemMeshComponent->SetSkeletalMesh(ItemMeshes[RandomIndex]);
	}
}

FItemStats AItemGenerator::GetItemStats() const
{
	//exact same as enemies since its just one mesh
	FItemStats FinalStats;

	if (ItemMeshComponent && ItemMeshComponent->SkeletalMesh && ItemStatsMap.Contains(ItemMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + ItemStatsMap[ItemMeshComponent->SkeletalMesh];		
	}

	//get a random item type from the enum using the MAX - 1
	int32 RandomIndex = FMath::RandRange(0, static_cast<int32>(EItemType::MAX) - 1); 
	FinalStats.ItemType = static_cast<EItemType>(RandomIndex);
	
	switch (FinalStats.ItemType)
	{
		case EItemType::Treasure: //Is a Treasure, no heals to add
			FinalStats.HealablesToAdd = 0.0f;
			break;
		case EItemType::Healable: //Is a healable, not worth anything
			FinalStats.Value = 0.0f;
			break;
		default:
		    break;
	}
	
	return FinalStats;
}



