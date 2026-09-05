// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_MagicMushroom.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"


// Sets default values
API_MagicMushroom::API_MagicMushroom()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// TODO: Add the rest of the stats here
void API_MagicMushroom::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->MaxHealth += StatIncreaseAmount;
		Player->MaxStamina += StatIncreaseAmount;
		
		Player->OnHealthChanged.Broadcast(Player->Health, Player->MaxHealth, false);
		Player->OnStaminaChanged.Broadcast(Player->Stamina, Player->MaxStamina);
	
		OnPassiveCollection();
	}
}

void API_MagicMushroom::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->MaxHealth -= StatIncreaseAmount;
		Player->MaxStamina -= StatIncreaseAmount;
		
		Player->OnHealthChanged.Broadcast(Player->Health, Player->MaxHealth, true);
		Player->OnStaminaChanged.Broadcast(Player->Stamina, Player->MaxStamina);
	}
}

void API_MagicMushroom::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}


