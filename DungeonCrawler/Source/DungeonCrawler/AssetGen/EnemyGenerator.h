// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "EnemyGenerator.generated.h"

USTRUCT (BlueprintType)
struct FEnimStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth;

	FEnimStats() : Damage(0), Health(0), MaxHealth(0) {}

	//never used this ether, used to add all stats together
	//afternote - still don't really get what this does but its essentially a function? (I'm not even sure im using it (I checked, i am))
	FEnimStats operator+(const FEnimStats& Other) const
	{
		FEnimStats result;
		result.Damage = Damage + Other.Damage;
		result.Health = Health + Other.Health;
		result.MaxHealth = MaxHealth + Other.MaxHealth;
		return result;
	}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnemyDeath);

UCLASS()
class DUNGEONCRAWLER_API AEnemyGenerator : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyGenerator();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FEnimStats Stats;

	UFUNCTION(BlueprintCallable, Category = EnemyStats)
	void ApplyEnemyHealthChange(float Value); //used for damage, can be called by player

	UPROPERTY(BlueprintAssignable, Category = EnemyStats)
	FOnEnemyHealthChanged HealthChanged;

	bool IsDead;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void OnConstruction(const FTransform& Transform) override;

	//detection for overlapping
	void NotifyActorBeginOverlap(AActor* OtherActor) override;
	void NotifyActorEndOverlap(AActor* OtherActor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float TurnSpeed = 10.0f; //turning for directional movement

private:
	//mesh/enemy generation
	void GenerateEnemyMesh();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = true))
	USkeletalMeshComponent* EnemyMeshComponent;

	UPROPERTY(EditAnywhere)
	TArray<USkeletalMesh*> EnemyMeshes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (AllowPrivateAccess = "true"))
	TMap<USkeletalMesh*, FEnimStats> EnemyStatsMap;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FEnimStats GetEnemyStats() const;

	//Death call
	UPROPERTY(BlueprintAssignable)
	FOnEnemyDeath EnemyDeath;
	
};
