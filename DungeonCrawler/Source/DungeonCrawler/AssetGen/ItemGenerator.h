// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemGenerator.generated.h"

UENUM(BlueprintType) 
enum class EItemType : uint8
{
	Treasure,
	Healable,
	MAX
};

USTRUCT (BlueprintType)
struct FItemStats
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemType ItemType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Value; //value for treasure
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealablesToAdd; //healables to add if its a healable
	
	FItemStats() :  ItemType(), Value(0), HealablesToAdd(0) {}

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

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

private:
	void GenerateItemMesh();

	UPROPERTY(EditAnywhere,BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* ItemMeshComponent;

	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> ItemMeshes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FItemStats> ItemStatsMap;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FItemStats GetItemStats() const;

};
