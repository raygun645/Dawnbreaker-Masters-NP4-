// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BehaviorTree.h"
#include "DungeonCrawler/AI/Components/EnemySwordTrace.h"
#include "DungeonCrawler/AssetGen/EnemyComps/LockOnInterface.h"
#include "GameFramework/Character.h"
#include "EnemyGenerator.generated.h"

UENUM(BlueprintType)
enum class EEnemyClass : uint8
{
	Swordsman,
	Mage,
	MAX
};

USTRUCT(BlueprintType)
struct FEnemyStats
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EEnemyClass ClassType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* ClassBT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth;

	FEnemyStats() : ClassType(), ClassBT(nullptr), Damage(0), Health(0), MaxHealth(0) {}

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

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnemyDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyLocked, bool, IsLockedOn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyAttack, float, DamageToDeal, UAnimMontage*, AttackMontage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyShoot, float, DamageToDeal);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnemyEndAttack);

UCLASS()
class DUNGEONCRAWLER_API AEnemyGenerator : public ACharacter, public IEnemySwordTrace, public ILockOnInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FEnemyStats Stats;

	UFUNCTION(BlueprintCallable, Category = EnemyStats)
	void ApplyEnemyHealthChange(float Value); //used for damage, can be called by player

	UPROPERTY(BlueprintAssignable, Category = EnemyStats)
	FOnEnemyHealthChanged HealthChanged;

	//hit reaction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Combat)
	UAnimMontage* HitReactionMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Enemy)
	bool IsDead;

	virtual void SwordTrace_Implementation() override;
	
	virtual void OnPlayerLockOn_Implementation() override;
	
	virtual void OnPlayerUnlock_Implementation() override;
	
	UPROPERTY(BlueprintAssignable)
	FOnEnemyShoot EnemyShot;
	
	// helper function for when the player locks to an enemy
	UPROPERTY(BlueprintAssignable)
	FOnEnemyLocked EnemyLockedOn;
	//void OnLockedOn();
	
	UPROPERTY(BlueprintCallable)
	FOnEnemyEndAttack EnemyEndAttack;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* ClassHatComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* EnemyWeaponComponent;
	
	UFUNCTION()
	void TestBind(float CurrentHealth);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* TestSound;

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
	FOnEnemyDeath EnemyDeath;

	UPROPERTY(BlueprintAssignable)
	FOnEnemyAttack EnemyAttack;
	
	
	UFUNCTION()
	void OnEnemyShoot(float DamageToDeal);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = EnemyMesh)
	TArray<UAnimMontage*> AttackMontages;
	
	// Class settings
	// Class helmets
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* SwordsmanHelm;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MageHelm;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* SwordsmanWeapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MageWeapon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* SwordsmanBT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* MageBT;
};
