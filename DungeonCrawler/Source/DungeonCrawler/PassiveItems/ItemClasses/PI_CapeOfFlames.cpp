// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_CapeOfFlames.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"


// Sets default values
API_CapeOfFlames::API_CapeOfFlames()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

void API_CapeOfFlames::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->DamageResistance += FlatResistanceToAdd;
		OnPassiveCollection();
	}
}

void API_CapeOfFlames::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->DamageResistance -= FlatResistanceToAdd;
	}
}

void API_CapeOfFlames::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}
