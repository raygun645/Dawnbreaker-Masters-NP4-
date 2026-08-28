// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "CellAuto.generated.h"

USTRUCT(BlueprintType)
struct FRoomPrefab
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prefab")
	TArray<FString> Rows;

	int32 GetWidth() const { return Rows.Num() > 0 ? Rows[0].Len() : 0; }
	int32 GetHeight() const { return Rows.Num(); }
};

//optimisation of enemy spawning
USTRUCT()
struct FEnemySpawnData
{
	GENERATED_BODY()
	FVector EnemyLocation; 
	TSubclassOf<AActor> AssetClass;
	bool bHasSpawned = false;
	AActor* SpawnedInstance = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelReady); //for player spawning

UCLASS()
class DUNGEONCRAWLER_API ACellAuto : public AActor
{
	GENERATED_BODY()
public:
	ACellAuto();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintAssignable, Category = "Level Generation")
	FOnLevelReady OnLevelReady; //event for when level is ready

	//for getting the transform of the player for delegate
	UFUNCTION(BlueprintPure, Category = "Level Generation")
	FTransform GetPlayerSpawnTransform() const { return PlayerSpawnTransform; }

protected:
	//Number of rows
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Map Generation")
	int32 Rows = 50;

	//number of columns
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Map Generation")
	int32 Cols = 50;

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

	//optimsation of walls and floors to help draw load
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Map Generation")
	UHierarchicalInstancedStaticMeshComponent* WallHISM;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Map Generation")
	UHierarchicalInstancedStaticMeshComponent* FloorHISM;
	
	TArray<TArray<bool>> Grid; //the grid for the level

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Map Generation", meta = (ToolTip = "Seeding for levels, 0 = random seed"))
	int32 Seed = 0; //seed for level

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

	//better path gen method
	void NewConnectRegions(TArray<TArray<FIntPoint>>& Regions); //improved connect algorithm
	
	//helper function similar to find region, finds the closest points between connected regions and unconnected regions
	TArray<FIntPoint> FindClosestPoints(const TArray<TArray<FIntPoint>>& ConnectedGroup, const TArray<TArray<FIntPoint>>& UnconnectedGroup);
	
	void CreateCorridor(FIntPoint PointA, FIntPoint PointB); //creates corridors using new algorithm

	TArray<TArray<FIntPoint>> FindRegions();
	
	
	//procedural asset gen
	UPROPERTY(EditAnywhere, Category = "Procedural Placement")
	TArray<TSubclassOf<AActor>> MainLevelAssetArray; //list of spawnable assets

	UPROPERTY(EditAnywhere, Category = "Procedural Placement")
	float ObjectSpawnChance = 0.2f; //20% chance to spawn an asset

	void SpawnRandomAsset(FVector Location);

	//start and end rooms for the generation
	FIntPoint StartPoint;
	FIntPoint EndPoint;
	FIntPoint PassivePoint;
	//void CarveRoom(const FIntPoint& TopLeft, int32 Width, int32 Height); //maybe replacing
	FIntPoint FindFarthestPoint(const FIntPoint& Start, const TArray<FIntPoint>& Region);
	void PlaceStartAndEndRooms();

	//fix for stopping enemies spawn in the start room
	FIntRect StartRoomRect;
	void SpawnStartRoomAssets(FVector Location);

	//Optimisation for enemy spawning and lag
	TArray<FEnemySpawnData> PendingEnemies;
	UPROPERTY(EditAnywhere, Category = "Optimization")
	float ActivationRadius = 2500.f; //Test for now
	void UpdateEnemyDormancy();

	UPROPERTY(EditAnywhere, Category = "Procedural Placement")
	TArray<TSubclassOf<AActor>> StartRoomAssetArray; //assets for starting room

	//prefab system for rooms since carving rooms isnt working
	void StampPrefab(const FIntPoint& TopLeft, const FRoomPrefab& Prefab);

	//settings for start/end rooms
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Room Generation")
	TSubclassOf<AActor> PlayerStartActor;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Room Generation")
	TSubclassOf<AActor> EndGoalActor;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Room Generation")
	TSubclassOf<AActor> PassiveRoomActor;

	//prefabs
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room Generation")
	TArray<class URoomPrefabDataAsset*> RoomPrefabs;

	//function to add outer wall to generations to avoid out of bounds scenarios
	void CreateOuterWall();
	
private:
	//players transform
	FTransform PlayerSpawnTransform;

};


//Class to hold prefabs for the level, only uses 2 elements currently
UCLASS()
class DUNGEONCRAWLER_API URoomPrefabDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prefab")
	FRoomPrefab Prefab;
};



