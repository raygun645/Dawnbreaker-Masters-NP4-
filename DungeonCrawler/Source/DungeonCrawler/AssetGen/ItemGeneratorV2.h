// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemGeneratorV2.generated.h"

UENUM(BlueprintType) 
enum class EItemTypeV2 : uint8
{
	Treasure,
	Healable,
	MAX
};

USTRUCT (BlueprintType)
struct FItemStatsV2
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemTypeV2 ItemType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Value; //value for treasure
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealablesToAdd; //healables to add if its a healable
	
	FItemStatsV2() :  ItemType(), Value(0), HealablesToAdd(0) {}

	//never used this ether, used to add all stats together
	//afternote - still don't really get what this does but its essentially a function? (I'm not even sure im using it (I checked, i am))
	FItemStatsV2 operator+(const FItemStatsV2& Other) const
	{
		FItemStatsV2 result;
		result.Value = Value + Other.Value;
		result.HealablesToAdd = Value + Other.HealablesToAdd;
		return result;
	}
};
UCLASS()
class DUNGEONCRAWLER_API AItemGeneratorV2 : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItemGeneratorV2();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FItemStatsV2 Stats;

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
	TMap<UStaticMesh*, FItemStatsV2> ItemStatsMap;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FItemStatsV2 GetItemStats() const;
};
