// Fill out your copyright notice in the Description page of Project Settings.


#include "NewEnemyGenerator.h"

// Sets default values
ANewEnemyGenerator::ANewEnemyGenerator()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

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
}

void ANewEnemyGenerator::GenerateEnemyMesh()
{
	if (EnemyMeshes.Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, EnemyMeshes.Num() - 1);

		GetMesh()->SetSkeletalMesh(EnemyMeshes[RandomIndex]);
	}
}


