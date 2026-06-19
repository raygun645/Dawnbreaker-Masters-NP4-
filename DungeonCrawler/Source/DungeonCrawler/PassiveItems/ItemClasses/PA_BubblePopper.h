// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "PA_BubblePopper.generated.h"

UCLASS()
class DUNGEONCRAWLER_API APA_BubblePopper : public APassiveItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APA_BubblePopper();
	
	virtual void OnEquip(ADungeonCrawlerCharacter* Player) override;
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) override;
	
	virtual void OnPassiveCollection() override;
	
	UFUNCTION()
	void TestFunction();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* TestSound;
};
