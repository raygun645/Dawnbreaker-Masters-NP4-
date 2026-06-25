// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_BubblePopper.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
API_BubblePopper::API_BubblePopper()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	Tags.Add("Passive");
}

void API_BubblePopper::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.AddDynamic(this, &API_BubblePopper::TestFunction);
		UE_LOG(LogTemp, Warning, TEXT("ITEM BOUND"));
		OnPassiveCollection();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ITEM NOT BOUND"));
	}
}

void API_BubblePopper::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.RemoveDynamic(this, &API_BubblePopper::TestFunction);
	}
}

void API_BubblePopper::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}

void API_BubblePopper::TestFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("Test Function Called"));
	UGameplayStatics::PlaySound2D(GetWorld(), TestSound);
}


