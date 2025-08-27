// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NewEnemyGenerator.generated.h"

USTRUCT(BlueprintType)
struct FEnemyStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth;

	FEnemyStats() : Damage(0), Health(0), MaxHealth(0) {}

	//same operator as the old generator for adding stats together
	FEnemyStats operator+(const FEnemyStats& other) const
	{
		FEnemyStats NewStats;
		NewStats.Damage = Damage + other.Damage;
		NewStats.Health = Health + other.Health;
		NewStats.MaxHealth = MaxHealth + other.MaxHealth;
		return NewStats;
	}
	
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FNOnEnemyHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FNOnEnemyDeath);

UCLASS()
class DUNGEONCRAWLER_API ANewEnemyGenerator : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANewEnemyGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FEnemyStats Stats;

	UFUNCTION(BlueprintCallable, Category = EnemyStats)
	void ApplyEnemyHealthChange(float Value); //used for damage, can be called by player

	UPROPERTY(BlueprintAssignable, Category = EnemyStats)
	FNOnEnemyHealthChanged HealthChanged;

	bool IsDead;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = EnemyMesh)
	TArray<USkeletalMesh*> EnemyMeshes;

	void GenerateEnemyMesh();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = StatMaps)
	TMap<USkeletalMesh*, FEnemyStats> EnemyMeshStatMap;

	UFUNCTION()
	FEnemyStats GetEnemyStats() const;

	UPROPERTY(BlueprintAssignable)
	FNOnEnemyDeath EnemyDeath;
	
};
