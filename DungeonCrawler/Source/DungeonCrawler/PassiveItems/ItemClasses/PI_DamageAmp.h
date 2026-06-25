// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "PI_DamageAmp.generated.h"

UCLASS()
class DUNGEONCRAWLER_API API_DamageAmp : public APassiveItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	API_DamageAmp();
	
	// Damage amp needs no other function as it purely buffs your damage multiplier by
	
	virtual void OnEquip(ADungeonCrawlerCharacter* Player) override;
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) override;
	virtual void OnPassiveCollection() override;
	
	UPROPERTY(EditAnywhere ,BlueprintReadWrite)
	float DamageAmpMultiplier; //0.25 per stack

};
