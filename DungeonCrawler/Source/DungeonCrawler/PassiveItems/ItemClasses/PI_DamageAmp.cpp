// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_DamageAmp.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"


// Sets default values
API_DamageAmp::API_DamageAmp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	Tags.Add("Passive");
}

void API_DamageAmp::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->DamageMultiplier += DamageAmpMultiplier;
		UE_LOG(LogTemp, Warning, TEXT("Player multiplier = %f"), Player->DamageMultiplier);
		OnPassiveCollection();
	}
}

void API_DamageAmp::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->DamageMultiplier -= DamageAmpMultiplier;
	}
}

void API_DamageAmp::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}


