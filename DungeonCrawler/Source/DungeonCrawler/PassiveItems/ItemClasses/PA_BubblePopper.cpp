// Fill out your copyright notice in the Description page of Project Settings.


#include "PA_BubblePopper.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APA_BubblePopper::APA_BubblePopper()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	Tags.Add("Passive");
}

void APA_BubblePopper::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.AddDynamic(this, &APA_BubblePopper::TestFunction);
		UE_LOG(LogTemp, Warning, TEXT("ITEM BOUND"));
		OnPassiveCollection();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ITEM NOT BOUND"));
	}
}

void APA_BubblePopper::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		Player->OnPlayerDeath.RemoveDynamic(this, &APA_BubblePopper::TestFunction);
	}
}

void APA_BubblePopper::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}

void APA_BubblePopper::TestFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("Test Function Called"));
	UGameplayStatics::PlaySound2D(GetWorld(), TestSound);
}


