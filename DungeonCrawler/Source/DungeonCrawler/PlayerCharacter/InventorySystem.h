// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventorySystem.generated.h"

class ADungeonCrawlerCharacter;
class APassiveItemBase;
class AWeaponGenerator;
class AItemGenerator;
//struct FWeaponStats;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPassiveItemsChanged, bool, ContainsSameItem);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCRAWLER_API UInventorySystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventorySystem();
	
	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnInventoryChanged OnInventoryChanged;
	
	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnPassiveItemsChanged OnPassiveItemsChanged;

	// Weapons
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxWeaponSlots = 5;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, category="Inventory")
	TArray<AWeaponGenerator*> Weapons;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddWeapon(AWeaponGenerator* WeaponToAdd);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DropWeapon(AWeaponGenerator* WeaponToDrop);
	
	// Buff items
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxBuffItemSlots = 4;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, category="Inventory")
	TArray<AItemGenerator*> BuffItems;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddBuffItem(AItemGenerator* ItemToAdd);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DropBuffItem(AItemGenerator* ItemToDrop, bool WasUsed);
	
	// Passive items (No drop function)
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, category="Inventory")
	TArray<TSubclassOf<APassiveItemBase>> PassiveItems;
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddPassiveItem(TSubclassOf<APassiveItemBase> PassiveToAdd);

	//this doesn't need an add function as its merely a value to increment/deincrement for healing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxHealingItems = 5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 CurrentHealingItems;

	// old debug inventory
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void PrintInventoryToScreen();

		
};
