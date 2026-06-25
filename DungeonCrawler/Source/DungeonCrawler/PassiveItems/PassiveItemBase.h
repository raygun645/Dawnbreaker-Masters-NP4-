// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Actor.h"
#include "PassiveItemBase.generated.h"

class ADungeonCrawlerCharacter;

USTRUCT(BlueprintType)
struct FItemDetails
{
	GENERATED_BODY()
	
	// Name for item
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
	FText ItemName;
	
	// multiline text for description
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display", meta = (MultiLine = "true"))
	FText ItemDescription; 
	
	// icon for item
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
	UTexture2D* ItemIcon; 
	
	FItemDetails()
	{
		ItemName = FText();
		ItemDescription = FText();
		ItemIcon = nullptr;
	}
	
};

UCLASS(Abstract)
class DUNGEONCRAWLER_API APassiveItemBase : public AActor
{
	GENERATED_BODY()
	
	/*
	 *	DO NOT EDIT 
	 *	All passive items should derive from this class as they should all share the same equip logic 
	 *	All items should have their own class for logic and then have a BP made for them for spawning purposes
	 */

public:
	APassiveItemBase();
	
	virtual void BeginPlay() override;
	
	virtual void OnEquip(ADungeonCrawlerCharacter* Player) PURE_VIRTUAL(APassiveItemBase::OnEquip, );
	virtual void OnUnequip(ADungeonCrawlerCharacter* Player) PURE_VIRTUAL(APassiveItemBase::OnUnequip, );
	
	virtual void OnPassiveCollection();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FItemDetails ItemDetails;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* ItemStaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetComponent* ItemStatBlock;
	
	UFUNCTION()
	void OnActorOverlap(AActor* OverlappedActor, AActor* OtherActor);
	
	UFUNCTION()
	void OnActorStopOverlap(AActor* OverlappedActor, AActor* OtherActor);
};
