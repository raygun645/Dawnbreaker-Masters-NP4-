// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemGenerator.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
AItemGenerator::AItemGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    
	ItemMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	ItemMeshComponent->SetupAttachment(RootComponent);
	SetActorEnableCollision(true);

	Tags.Add(TEXT("Item"));
}

void AItemGenerator::SetItemActive(bool IsActive)
{
	SetActorHiddenInGame(!IsActive);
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

	Stats = GetItemStats();
	
	if (Stats.ItemType == EItemType::BuffItem)
	{
		GenerateBuffItemMesh();
	}
}

void AItemGenerator::GenerateItemMesh()
{
	if (ItemMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, ItemMeshes.Num() - 1);
		ItemMeshComponent->SetStaticMesh(ItemMeshes[RandomIndex]);
	}
}

FItemStats AItemGenerator::GetItemStats() const
{
	FItemStats FinalStats;

	if (ItemMeshComponent && ItemMeshComponent->GetStaticMesh() && ItemStatsMap.Contains(ItemMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + ItemStatsMap[ItemMeshComponent->GetStaticMesh()];		
	}

	//get a random item type from the enum using the MAX - 1
	int32 RandomItemType = FMath::RandRange(0, static_cast<int32>(EItemType::MAX) - 1); 
	FinalStats.ItemType = static_cast<EItemType>(RandomItemType);
	
	switch (FinalStats.ItemType)
	{
	case EItemType::Treasure: //Is a Treasure, no heals to add
		FinalStats.HealablesToAdd = 0.0f;
		break;
	case EItemType::Healable: //Is a healable, not worth anything
		FinalStats.Value = 0.0f;
		break;
	case EItemType::BuffItem: // if its a buff, no value or added heals
		{ // requires scope ({}) due to switches not being able to introduce new varaibles within a case
			FinalStats.HealablesToAdd = 0.0f;
			FinalStats.Value = 0.0f;
			
			int32 RandomBuffType = FMath::RandRange(0, static_cast<int32>(EBuffType::MAX) - 1); 
			FinalStats.BuffType = static_cast<EBuffType>(RandomBuffType); // give random buff
			break;
		}
	default:
		break;
	}
	
	return FinalStats;
}

void AItemGenerator::GenerateBuffItemMesh()
{
	if (BuffItemMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, BuffItemMeshes.Num() - 1);
		ItemMeshComponent->SetStaticMesh(BuffItemMeshes[RandomIndex]);
	}
}

bool AItemGenerator::UseItem(EBuffType TypeOfBuff, ADungeonCrawlerCharacter* AffectedPlayer)
{
	if (!GetWorldTimerManager().IsTimerActive(BuffTimerHandle))
	{
		switch (TypeOfBuff)
		{
		case EBuffType::DamageBuff:
			StartDamageBuff(AffectedPlayer);
			break;
		case EBuffType::MaxHealthBuff:
			StartMaxHealthBuff(AffectedPlayer);
			break;
		case EBuffType::SpeedBuff:
			StartSpeedBuff(AffectedPlayer);
			break;
		default:
			UE_LOG(LogTemp, Warning, TEXT("Unknown Buff Type or buff not valid"));
			break;
		}
		
		return true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Buff is already in use, only one at a time"));
		return false;
	}
	
}

void AItemGenerator::StartDamageBuff(ADungeonCrawlerCharacter* AffectedPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("Damage buff GOOOOOOOOOOOOOOOOOOO"));
	UE_LOG(LogTemp, Warning, TEXT("Damage pre-buff = %f"), AffectedPlayer->DamageMultiplier);
	AffectedPlayer->DamageMultiplier += DamageBuffMultiplier;
	UE_LOG(LogTemp, Warning, TEXT("Damage post-buff = %f"), AffectedPlayer->DamageMultiplier);
	
	GetWorldTimerManager().SetTimer(BuffTimerHandle, [this, AffectedPlayer]()
	{
		EndDamageBuff(AffectedPlayer);
		
	}, BuffDuration, false);
}

void AItemGenerator::EndDamageBuff(ADungeonCrawlerCharacter* AffectedPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("Damage buff STOOOOOOOOOOOOOOOOOOOP"));
	AffectedPlayer->DamageMultiplier -= DamageBuffMultiplier;
	UE_LOG(LogTemp, Warning, TEXT("Damage end-buff = %f"), AffectedPlayer->DamageMultiplier);
}

void AItemGenerator::StartMaxHealthBuff(ADungeonCrawlerCharacter* AffectedPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("Health buff GOOOOOOOOOOOOOOOOOOO"));
	AffectedPlayer->MaxHealth += MaxHealthBuffValue;
	AffectedPlayer->OnHealthChanged.Broadcast(AffectedPlayer->Health, AffectedPlayer->MaxHealth, false);
}

void AItemGenerator::StartSpeedBuff(ADungeonCrawlerCharacter* AffectedPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("Speed buff GOOOOOOOOOOOOOOOOOOO"));
	UE_LOG(LogTemp, Warning, TEXT("Damage end-buff = %f"), AffectedPlayer->GetCharacterMovement()->MaxWalkSpeed);
	AffectedPlayer->GetCharacterMovement()->MaxWalkSpeed *= SpeedBuffMultiplier;
	UE_LOG(LogTemp, Warning, TEXT("Damage end-buff = %f"), AffectedPlayer->GetCharacterMovement()->MaxWalkSpeed);
	
	GetWorldTimerManager().SetTimer(BuffTimerHandle, [this, AffectedPlayer]()
	{
		EndSpeedBuff(AffectedPlayer);
		
	}, BuffDuration, false);
}

void AItemGenerator::EndSpeedBuff(ADungeonCrawlerCharacter* AffectedPlayer)
{
	UE_LOG(LogTemp, Warning, TEXT("Speed buff STOOOOOOOOOOOOOOOOOOOP"));
	AffectedPlayer->GetCharacterMovement()->MaxWalkSpeed /= SpeedBuffMultiplier;
	UE_LOG(LogTemp, Warning, TEXT("Damage end-buff = %f"), AffectedPlayer->GetCharacterMovement()->MaxWalkSpeed);
}
