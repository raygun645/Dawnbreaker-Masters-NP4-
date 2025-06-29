// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CellAuto.generated.h"

UCLASS()
class DUNGEONCRAWLER_API ACellAuto : public AActor
{
	GENERATED_BODY()
public:
	ACellAuto();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

protected:
	//Number of rows
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Map Generation")
	int32 Rows = 50;

	//number of columns
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	int32 Cols = 50;

	//TODO: Add limiters to these variables

	//the probability of each cell being a wall 
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	float InitialFillPercentage = 0.45f;

	//the minimum number of live cells together to make a wall
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	float WallBirthLimit = 4;

	//the max number of live cells together for a wall to remain a wall and not become empty
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	float WallDeathLimit = 3;
	
	//number of iterations for the CA to run
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	int32 SimulationSteps = 5;

	//mesh for the walls (used to be cells)
	UPROPERTY(EditAnywhere, Category = "Map Generation")
	TSubclassOf<AActor> WallMesh;

	//added a floor mesh
	UPROPERTY(EditAnywhere, Category = "Map Generation")
	TSubclassOf<AActor> FloorMesh;

	TArray<TArray<bool>> Grid;

	//initalizes grid
	void InitializeGrid();
	//generates map based off CA rules
	void GenerateMap();
	//visualises the map in the game world
	void DisplayMap();
	//performs a "step" of the CA
	void SimulateAutomaton();
	//counts the number of live neighbours 
	int32 CountAliveNeighbors(int32 X, int32 Y) const;
	//checks if a position is in bounds of the grid
	bool IsInBounds(int32 X, int32 Y) const;

	//DFS path gen
	void Pathgen();
	void CarvePath(int32 X, int32 Y, TArray<TArray<bool>>& Visited);
	TArray<TArray<FIntPoint>> FindRegions();
	void ConnectRegions(const TArray<TArray<FIntPoint>>& Regions);

	//Trial path gen method
	void NewConnectRegions(TArray<TArray<FIntPoint>>& Regions); //improved connect algorithm
	//helper function similar to find region, finds the closest points between connected regions and unconnected regions
	TArray<FIntPoint> FindClosestPoints(const TArray<TArray<FIntPoint>>& ConnectedGroup, const TArray<TArray<FIntPoint>>& UnconnectedGroup);
	void CreateCorridor(FIntPoint PointA, FIntPoint PointB); //creates corridors using new algorithm
	
	
	//procedural asset gen
	UPROPERTY(EditAnywhere, Category = "Procedural Placement")
	TArray<TSubclassOf<AActor>> AssetArray; //list of spawnable assets

	UPROPERTY(EditAnywhere, Category = "Procedural Placement")
	float ObjectSpawnChance = 0.2f; //20% chance to spawn an asset

	void SpawnRandomAsset(FVector Location);

};



