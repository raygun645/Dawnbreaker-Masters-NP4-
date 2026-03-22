// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponGenerator.generated.h"

//Never used a struct in Unreal before but here goes
//afternote - this is good for storing stats for items and other things 
USTRUCT (BlueprintType)
struct FWeaponStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float KnockbackForce; // Knockback to be treated differently
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StaminaCost;

	FWeaponStats() : Damage(0), KnockbackForce(0), StaminaCost(0) {}

	//never used this ether, used to add all stats together
	//afternote - still don't really get what this does but its essentially a function? (I'm not even sure im using it (I checked, i am))
	FWeaponStats operator+(const FWeaponStats& Other) const
	{
		FWeaponStats result;
		result.Damage = Damage + Other.Damage;
		result.StaminaCost = StaminaCost + Other.StaminaCost;
		return result;
	}
};

UCLASS()
class DUNGEONCRAWLER_API AWeaponGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FWeaponStats Stats;

	//gets the weapon stats
	UFUNCTION(BlueprintCallable, Category = Weapon)
	FWeaponStats GetWepStats() const;

	// for hiding and showing weapons
	void SetWeaponActive(bool IsActive);

protected:
	// Called to construct the actor before spawn
	virtual void OnConstruction(const FTransform& Transform) override;

private:
	//functions for generation
	void GenerateWeaponMesh();
	void GenerateBarrelMesh();
	void GenerateScopeMesh();
	void GenerateGripMesh();
	void GenerateMagMesh();
	void GenerateStockMesh();

	//component variables
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* WeaponMeshComponent;
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* BarrelMeshComponent;
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* ScopeMeshComponent;
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* GripMeshComponent;
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* MagMeshComponent;
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* StockMeshComponent;

	//arrays for assets
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> WeaponMeshes;
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> BarrelMeshes;
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> ScopeMeshes;
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> GripMeshes;
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> MagMeshes;
	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> StockMeshes;

	//Stat maps for parts
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> WeaponStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> BarrelStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> ScopeStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> GripStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> MagStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FWeaponStats> StockStatsMap;

	
	
};
