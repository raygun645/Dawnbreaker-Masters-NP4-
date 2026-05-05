// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponGenerator.generated.h"

class UNiagaraSystem;

USTRUCT(BlueprintType)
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
	FWeaponStats GetWeaponStats() const;

	// for hiding and showing weapons
	void SetWeaponActive(bool IsActive);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FVector WeaponTipLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FVector WeaponBaseLocation;
	
	UFUNCTION(BlueprintCallable, Category = Weapon)
	void UpdateWeaponTracePoints();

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
	void GenerateWeaponTrail();

	//component variables
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* HandleMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* HeadMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* HiltMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* BladeGripMeshComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PommelMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* ChosenWeaponTrail;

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
	
	UPROPERTY(EditAnywhere)
	TArray<UNiagaraSystem*> WeaponTrails;

	//Stat maps for parts
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStats> HandleStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStats> HeadStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStats> HiltStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStats> BladeGripStatsMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TMap<UStaticMesh*, FWeaponStats> PommelStatsMap;
	
	//helper to find the weapon tip/base on meshes
	UMeshComponent* FindMeshWithSocket(FName Socket);
	
	//components to find socket locations
	UPROPERTY()
	UMeshComponent* TipSocketComponent;
	UPROPERTY()
	UMeshComponent* BaseSocketComponent;
	
	//function to cache the locations for trace attacks 
	void CacheTraceComponents();
};
