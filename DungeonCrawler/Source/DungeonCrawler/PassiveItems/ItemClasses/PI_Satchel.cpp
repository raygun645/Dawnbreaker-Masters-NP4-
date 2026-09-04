// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_Satchel.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"


// Sets default values
API_Satchel::API_Satchel()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void API_Satchel::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->InventorySystem->MaxWeaponSlots += InventoryIncreaseAmount;
		Player->InventorySystem->MaxHealingItems += InventoryIncreaseAmount;
		Player->InventorySystem->MaxBuffItemSlots += InventoryIncreaseAmount;
		
		OnPassiveCollection();
	}
}

void API_Satchel::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	// in theory this would crash the game or cause an error BUT players cannot unequip items soo its fine for now
	if (Player)
	{
		Player->InventorySystem->MaxWeaponSlots -= InventoryIncreaseAmount;
		Player->InventorySystem->MaxHealingItems -= InventoryIncreaseAmount;
		Player->InventorySystem->MaxBuffItemSlots -= InventoryIncreaseAmount;
	}
}

void API_Satchel::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}



