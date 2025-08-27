// Fill out your copyright notice in the Description page of Project Settings.


#include "NewEnemyGenerator.h"

// Sets default values
ANewEnemyGenerator::ANewEnemyGenerator()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

void ANewEnemyGenerator::ApplyEnemyHealthChange(float Value)
{
	//same as the player function (-Value = dmg / +value = heal)
	Stats.Health += Value;
	Stats.Health = FMath::Clamp(Stats.Health, 0, Stats.MaxHealth);

	HealthChanged.Broadcast(Stats.Health, Stats.MaxHealth);

	if (Stats.Health <= 0)
	{
		
		UE_LOG(LogTemp, Warning, TEXT("EnemyDead!!!"));
		EnemyDeath.Broadcast();//For the UI

		IsDead = true;
		
	}
}

// Called when the game starts or when spawned
void ANewEnemyGenerator::BeginPlay()
{
	Super::BeginPlay();
	
}

void ANewEnemyGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	GenerateEnemyMesh();

	//gets the stats and sets them
	FEnemyStats CombinedStats = GetEnemyStats();
	Stats = CombinedStats;
	Stats.Health = Stats.MaxHealth;
}

void ANewEnemyGenerator::GenerateEnemyMesh()
{
	if (EnemyMeshes.Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, EnemyMeshes.Num() - 1);
		//Tweak here to use the inhereted mesh from base character (Different to old gen)
		GetMesh()->SetSkeletalMesh(EnemyMeshes[RandomIndex]);
	}
}

FEnemyStats ANewEnemyGenerator::GetEnemyStats() const
{
	//Looks a lot cleaner than its predecessor

	//gets the current mesh asset
	USkeletalMesh* CurrentMesh = GetMesh()->GetSkeletalMeshAsset();

	//checks that is is valid and the stat map contains it 
	if (CurrentMesh && EnemyMeshStatMap.Contains(CurrentMesh))
	{
		//returns the current meshes stats
		return EnemyMeshStatMap[CurrentMesh];
	}

	//fallback if mesh isnt valid
	return FEnemyStats();
}


