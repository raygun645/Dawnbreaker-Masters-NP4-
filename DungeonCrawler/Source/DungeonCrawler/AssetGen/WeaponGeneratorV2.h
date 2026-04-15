// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponGeneratorV2.generated.h"
USTRUCT (BlueprintType)
struct FWeaponStatsV2
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float KnockbackForce; // Knockback to be treated differently
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StaminaCost;

	FWeaponStatsV2() : Damage(0), KnockbackForce(0), StaminaCost(0) {}

	//never used this ether, used to add all stats together
	//afternote - still don't really get what this does but its essentially a function? (I'm not even sure im using it (I checked, i am))
	FWeaponStatsV2 operator+(const FWeaponStatsV2& Other) const
	{
		FWeaponStatsV2 result;
		result.Damage = Damage + Other.Damage;
		result.StaminaCost = StaminaCost + Other.StaminaCost;
		return result;
	}
};

UCLASS()
class DUNGEONCRAWLER_API AWeaponGeneratorV2 : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponGeneratorV2();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FWeaponStatsV2 Stats;

	//gets the weapon stats
	UFUNCTION(BlueprintCallable, Category = Weapon)
	FWeaponStatsV2 GetWeaponStats() const;

	// for hiding and showing weapons
	void SetWeaponActive(bool IsActive);

protected:
	// Called to construct the actor before spawn
	virtual void OnConstruction(const FTransform& Transform) override;

private:
	//functions for generation
	void GenerateWeaponHandleMesh();
	void GenerateHeadMesh();
	void GenerateHiltMesh();
	void GenerateGripMesh();
	void GeneratePommelMesh();

	//component variables
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* HandleMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* HeadMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* HiltMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* BladeGripMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PommelMeshComponent;

	//arrays for assets
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> HandleMeshes;
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> HeadMeshes;
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> HiltMeshes;
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> BladeGripMeshes;
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> PommelMeshes;

	//Stat maps for parts
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStatsV2> HandleStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStatsV2> HeadStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStatsV2> HiltStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStatsV2> BladeGripStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStatsV2> PommelStatsMap;
};
