// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NewEnemyGenerator.generated.h"

UCLASS()
class DUNGEONCRAWLER_API ANewEnemyGenerator : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANewEnemyGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = EnemyMesh)
	TArray<USkeletalMesh*> EnemyMeshes;

	void GenerateEnemyMesh();

public:	
	
};
