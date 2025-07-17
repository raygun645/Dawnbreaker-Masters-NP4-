// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventorySystem.generated.h"

class AWeaponGenerator;
//struct FWeaponStats;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCRAWLER_API UInventorySystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventorySystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, category="Inventory")
	TArray<AWeaponGenerator*> Weapons;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool AddWeapon(AWeaponGenerator* WeaponToAdd);

		
};
