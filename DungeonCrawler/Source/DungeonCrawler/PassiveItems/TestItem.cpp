// Fill out your copyright notice in the Description page of Project Settings.


#include "TestItem.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ATestItem::ATestItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ATestItem::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.AddDynamic(this, &ATestItem::TestFunction);
		UE_LOG(LogTemp, Warning, TEXT("ITEM BOUND"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ITEM NOT BOUND"));
	}
}

void ATestItem::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.RemoveDynamic(this, &ATestItem::TestFunction);
	}
}

void ATestItem::TestFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("Test Function Called"));
	UGameplayStatics::PlaySound2D(GetWorld(), TestSound);
}


