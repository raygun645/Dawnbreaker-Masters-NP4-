// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PassiveItemBase.generated.h"

class ADungeonCrawlerCharacter;

UCLASS()
class DUNGEONCRAWLER_API APassiveItemBase : public AActor
{
	GENERATED_BODY()

public:
	virtual void OnEquip(ADungeonCrawlerCharacter* Player) PURE_VIRTUAL(APassiveItemBase::OnEquip, );
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) PURE_VIRTUAL(APassiveItemBase::OnUnequip, );
};
