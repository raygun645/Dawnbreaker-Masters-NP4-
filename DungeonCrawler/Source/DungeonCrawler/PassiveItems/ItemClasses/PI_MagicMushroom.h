// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "PI_MagicMushroom.generated.h"

UCLASS()
class DUNGEONCRAWLER_API API_MagicMushroom : public APassiveItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	API_MagicMushroom();

	virtual void OnEquip(ADungeonCrawlerCharacter* Player) override;
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) override;
	
	virtual void OnPassiveCollection() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StatIncreaseAmount;
};
