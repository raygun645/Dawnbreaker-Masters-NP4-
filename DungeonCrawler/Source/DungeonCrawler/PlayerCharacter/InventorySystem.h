// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventorySystem.generated.h"

class AWeaponGenerator;
//struct FWeaponStats;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponAdded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponRemoved);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCRAWLER_API UInventorySystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventorySystem();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxInventorySlots = 5;

	//this doesn't need an add function as its merely a value to increment/deincrement for healing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxHealingItems = 5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 CurrentHealingItems;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, category="Inventory")
	TArray<AWeaponGenerator*> Weapons;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddWeapon(AWeaponGenerator* WeaponToAdd);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DropWeapon(AWeaponGenerator* WeaponToDrop);

	UPROPERTY(blueprintAssignable, Category="Inventory")
	FOnWeaponAdded OnWeaponAdded;
	
	UPROPERTY(blueprintAssignable, Category="Inventory")
	FOnWeaponAdded OnWeaponRemoved;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void PrintInventoryToScreen();

		
};
