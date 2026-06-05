// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "GameFramework/Actor.h"
#include "ItemGenerator.generated.h"

class ADungeonCrawlerCharacter;

UENUM(BlueprintType) 
enum class EItemType : uint8
{
	Treasure,
	Healable,
	BuffItem,
	MAX
};

UENUM(BlueprintType)
enum class EBuffType : uint8
{
	DamageBuff,
	MaxHealthBuff,
	SpeedBuff, 
	MAX
};

USTRUCT (BlueprintType)
struct FItemStats
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemType ItemType; // determines the type of item
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EBuffType BuffType; // only if the item type is "Buff item"
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Value; //value for treasure
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealablesToAdd; //healables to add if its a healable
	
	FItemStats() :  ItemType(), BuffType(), Value(0), HealablesToAdd(0) {}

	//never used this ether, used to add all stats together
	//afternote - still don't really get what this does but its essentially a function? (I'm not even sure im using it (I checked, i am))
	FItemStats operator+(const FItemStats& Other) const
	{
		FItemStats result;
		result.Value = Value + Other.Value;
		result.HealablesToAdd = Value + Other.HealablesToAdd;
		return result;
	}
};
UCLASS()
class DUNGEONCRAWLER_API AItemGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItemGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FItemStats Stats;
	
	void SetItemActive(bool IsActive);
	
	UFUNCTION(BlueprintCallable, Category = "Useable item")
	bool UseItem(EBuffType TypeOfBuff, ADungeonCrawlerCharacter* AffectedPlayer); //Checks what kind of buff should be used and returns if it was used successfully

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item", meta = (AllowPrivateAccess = "true"))
	float BuffDuration;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

private:
	void GenerateItemMesh();

	UPROPERTY(EditAnywhere,BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ItemMeshComponent;

	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> ItemMeshes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FItemStats> ItemStatsMap;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FItemStats GetItemStats() const;
	
	// Item buff things 
	void GenerateBuffItemMesh();
	
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> BuffItemMeshes;
	
	FTimerHandle BuffTimerHandle;
	
	// Damage buff variables
	void StartDamageBuff(ADungeonCrawlerCharacter* AffectedPlayer);
	void EndDamageBuff(ADungeonCrawlerCharacter* AffectedPlayer);
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item | Damage buff", meta = (AllowPrivateAccess = "true"))
	float DamageBuffMultiplier;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item | Damage buff", meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* DamageBuffSystem;
	
	// Max HP buff variables
	void StartMaxHealthBuff(ADungeonCrawlerCharacter* AffectedPlayer);
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item | Health buff", meta = (AllowPrivateAccess = "true"))
	float MaxHealthBuffValue;
	
	// Speed buff variables
	void StartSpeedBuff(ADungeonCrawlerCharacter* AffectedPlayer);
	void EndSpeedBuff(ADungeonCrawlerCharacter* AffectedPlayer);
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item | Speed buff", meta = (AllowPrivateAccess = "true"))
	float SpeedBuffMultiplier;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Useable item | Speed buff", meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* SpeedBuffSystem;
};
