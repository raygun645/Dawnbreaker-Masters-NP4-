// Fill out your copyright notice in the Description page of Project Settings.


#include "InventorySystem.h"
#include "DungeonCrawler/AssetGen/WeaponGenerator.h"

// Sets default values for this component's properties
UInventorySystem::UInventorySystem()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}

void UInventorySystem::AddWeapon(AWeaponGenerator* WeaponToAdd)
{
	//adds weapon then sets that weapons colliders to false and disappears it
	if (!WeaponToAdd)
	{
		return;
	}

	Weapons.Add(WeaponToAdd);
	OnWeaponAdded.Broadcast();

	WeaponToAdd->SetActorHiddenInGame(true);
	WeaponToAdd->SetActorEnableCollision(false);
	WeaponToAdd->SetActorTickEnabled(false);

	UE_LOG(LogTemp, Warning, TEXT("Picked up %s. Inventory now has %d items."), *WeaponToAdd->GetName(), Weapons.Num());
}



