// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "TestItem.generated.h"

UCLASS()
class DUNGEONCRAWLER_API ATestItem : public APassiveItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATestItem();
	
	virtual void OnEquip(ADungeonCrawlerCharacter* Player) override;
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) override;
	
	virtual void OnPassiveCollection() override;
	
	UFUNCTION()
	void TestFunction();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* TestSound;
};
