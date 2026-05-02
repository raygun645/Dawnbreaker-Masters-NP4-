// Fill out your copyright notice in the Description page of Project Settings.


#include "InventorySystem.h"
#include "DungeonCrawler/AssetGen/WeaponGenerator.h"

// Sets default values for this component's properties
UInventorySystem::UInventorySystem()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	//inital amount of heals
	CurrentHealingItems = MaxHealingItems;
	
}

void UInventorySystem::AddWeapon(AWeaponGenerator* WeaponToAdd)
{
	if (Weapons.Num() < MaxInventorySlots)
	{
		//adds weapon then sets that weapons colliders to false and disappears it
		if (!WeaponToAdd)
		{
			return;
		}

		Weapons.Add(WeaponToAdd);
		OnWeaponsChanged.Broadcast();

		WeaponToAdd->SetActorHiddenInGame(true);
		WeaponToAdd->SetActorEnableCollision(false);
		WeaponToAdd->SetActorTickEnabled(false);
		//WeaponToAdd->HandleMeshComponent->SetSimulatePhysics(false);

		UE_LOG(LogTemp, Warning, TEXT("Picked up %s. Inventory now has %d items."), *WeaponToAdd->GetName(), Weapons.Num());
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Inventory FULL"));
	}
	
}

void UInventorySystem::DropWeapon(AWeaponGenerator* WeaponToDrop)
{
	if (!WeaponToDrop)
	{
		return;
	}
	
	FDetachmentTransformRules DetachmentTransformRules(EDetachmentRule::KeepWorld, false);
	WeaponToDrop->DetachFromActor(DetachmentTransformRules);
	
	WeaponToDrop->SetActorEnableCollision(true);
	WeaponToDrop->SetActorTickEnabled(true);
	//WeaponToDrop->HandleMeshComponent->SetSimulatePhysics(true);
	
	if (Weapons.Contains(WeaponToDrop))
	{
		Weapons.Remove(WeaponToDrop);
		
	}
	
	OnWeaponsChanged.Broadcast();
}

void UInventorySystem::PrintInventoryToScreen()
{
	//check to ensure GEngine is available
	if (!GEngine)
	{
		return;
	}

	//loop through the weapons and print each one
	for (int32 i = 0; i < Weapons.Num(); ++i)
	{
		if (Weapons[i])
		{
			FString WeaponName = Weapons[i]->GetName();
			float WeaponDamage = Weapons[i]->Stats.Damage;
			float WeaponKBForce = Weapons[i]->Stats.KnockbackForce;
			float WeaponStamCost = Weapons[i]->Stats.StaminaCost;
			
			FString DebugMessage = FString::Printf(TEXT("Slot %d: %s | Damage - %f | Knockback - %f | Stamina cost - %f")
				, i + 1, *WeaponName, WeaponDamage, WeaponKBForce ,WeaponStamCost);
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Emerald, DebugMessage, false);
		}
		else
		{
			FString DebugMessage = FString::Printf(TEXT("Slot %d: NULL"), i);
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, DebugMessage);
		}
	}

	//debug string for healing items
	FString HealingDebugMessage = FString::Printf(TEXT("Healing Items - %i/%i"), CurrentHealingItems, MaxHealingItems);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, HealingDebugMessage);

	//title for the debug info
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("___ INVENTORY ___"));
}



