// Fill out your copyright notice in the Description page of Project Settings.


#include "PI_PhantomHourglass.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
API_PhantomHourglass::API_PhantomHourglass()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void API_PhantomHourglass::OnEquip(ADungeonCrawlerCharacter* Player)
{
	if (Player)
	{
		// add the time increase to the current time dilation
		
		UE_LOG(LogTemp, Warning, TEXT("Pre Time Dilation = %f"), UGameplayStatics::GetGlobalTimeDilation(GetWorld()));
		
		float NewTimeDilation = UGameplayStatics::GetGlobalTimeDilation(GetWorld()) + TimeIncrease;
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), NewTimeDilation);
		
		UE_LOG(LogTemp, Warning, TEXT("Post Time Dilation = %f"), UGameplayStatics::GetGlobalTimeDilation(GetWorld()));
		OnPassiveCollection();
	}
}

void API_PhantomHourglass::OnUnequip(ADungeonCrawlerCharacter* Player)
{
	// revert the time dilation in the same way
	
	if (Player)
	{
		float NewTimeDilation = UGameplayStatics::GetGlobalTimeDilation(GetWorld()) - TimeIncrease;
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), NewTimeDilation);
	}
}

void API_PhantomHourglass::OnPassiveCollection()
{
	Super::OnPassiveCollection();
}
