// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventorySystem.generated.h"

class AWeaponGenerator;
//struct FWeaponStats;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponAdded);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCRAWLER_API UInventorySystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventorySystem();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxInventorySlots = 5;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, category="Inventory")
	TArray<AWeaponGenerator*> Weapons;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddWeapon(AWeaponGenerator* WeaponToAdd);

	UPROPERTY(blueprintAssignable, Category="Inventory")
	FOnWeaponAdded OnWeaponAdded;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void PrintInventoryToScreen();

		
};
