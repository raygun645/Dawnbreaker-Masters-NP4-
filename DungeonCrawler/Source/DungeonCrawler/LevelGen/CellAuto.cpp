// Fill out your copyright notice in the Description page of Project Settings.


#include "CellAuto.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Runtime/VerseCompiler/Public/uLang/Parser/VerseGrammar.h"

/*
 * This is the final algorithm chosen for the game level, it contains:
 * 
 *   * Cellular automata level generator w/ DFS for path carving
 *   * Hybrid Random placement algorithm for in-game assets
 *   * Fix from NP3 for ensuring that the level is navigable by both AI agents and the player
 *
 *   TODO:
 *   * Test each asset within the level to ensure that they all work both independantly and together
 *   * Add code to ensure there is always and entrance and an exit to the level and they can be navigated to
 *   
 */

ACellAuto::ACellAuto()
{
	//PrimaryActorTick.bCanEverTick = false;
}

void ACellAuto::BeginPlay()
{
	Super::BeginPlay();

	InitializeGrid();
	GenerateMap();
	DisplayMap();
}

void ACellAuto::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACellAuto::InitializeGrid()
{
	Grid.SetNum(Rows);

	for (int32 i = 0; i < Rows; ++i)
	{
		Grid[i].Init(false, Cols);
	}
}

void ACellAuto::GenerateMap()
{
	//Fill the grid with initial cells randomly
	for (int32 i = 0; i < Rows; ++i)
	{
		for (int32 j = 0; j < Cols; ++j)
		{
			Grid[i][j] = FMath::FRand() < InitialFillPercentage;
		}
	}

	//Perform cellular automaton steps
	for (int32 i = 0; i < SimulationSteps; ++i)
	{
		SimulateAutomaton();
	}

	// Add pathways 
	//Pathgen();

	TArray<TArray<FIntPoint>> Regions = FindRegions();

	//new trial algorithm
	NewConnectRegions(Regions);
}

void ACellAuto::DisplayMap()
{
	UWorld* World = GetWorld();
	if (World)
	{
		//this fix was added in NP3 to allow the level to be navigable by an AI agent as well as a player
		FVector MeshSize = FVector(100.f, 100.f, 0.f);

		if (WallMesh)
		{
			AActor* TempWall = World->SpawnActor<AActor>(WallMesh,FVector::ZeroVector,FRotator::ZeroRotator);
			if (TempWall)
			{
				FVector Origin, BoxExtents;
				TempWall->GetActorBounds(false, Origin, BoxExtents);
				MeshSize = BoxExtents * 2.0f;
				TempWall->Destroy();
			}
		}
		
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		FVector SpawnLocation;
		FRotator SpawnRotation;

		for (int32 i = 0; i < Rows; ++i)
		{
			for (int32 j = 0; j < Cols; ++j)
			{
				// Adjust as needed since this is where it spawns in the world
				SpawnLocation = FVector(i * MeshSize.X, j * MeshSize.Y, 0.f);
                
				SpawnRotation = FRotator::ZeroRotator;

				AActor* SpawnedActor = nullptr;

				if (Grid[i][j])
				{
					SpawnedActor = World->SpawnActor<AActor>(WallMesh, SpawnLocation, SpawnRotation, SpawnParams);
				}
				else
				{
					SpawnedActor = World->SpawnActor<AActor>(FloorMesh, SpawnLocation, SpawnRotation, SpawnParams);

					// Randomly spawn objects on some floor tiles
					if (FMath::FRand() < ObjectSpawnChance) 
					{
						SpawnRandomAsset(SpawnLocation);
					}
				}
			}
		}
	}
}

void ACellAuto::SimulateAutomaton()
{
	TArray<TArray<bool>> NextGrid = Grid;

	for (int32 i = 0; i < Rows; ++i)
	{
		for (int32 j = 0; j < Cols; ++j)
		{
			int32 AliveNeighbors = CountAliveNeighbors(i, j);

			if (Grid[i][j])
			{
				if (AliveNeighbors < WallDeathLimit)
				{
					NextGrid[i][j] = false;
				}
			}
			else
			{
				if (AliveNeighbors > WallBirthLimit)
				{
					NextGrid[i][j] = true;
				}
			}
		}
	}

	Grid = NextGrid;
}

int32 ACellAuto::CountAliveNeighbors(int32 X, int32 Y) const
{
	int32 AliveCount = 0;
	
	for (int32 i = -1; i <= 1; ++i)
	{
		for (int32 j = -1; j <= 1; ++j)
		{
			if (i == 0 && j == 0) continue; //skip the cell itself

			int32 nx = X + i;
			int32 ny = Y + j;

			//if neighbor is out of bounds, treat it as a wall.
			if (!IsInBounds(nx, ny))
			{
				AliveCount++;
			}
			else if (Grid[nx][ny]) //else, check the grid
			{
				AliveCount++;
			}
		}
	}
	return AliveCount;
}

bool ACellAuto::IsInBounds(int32 X, int32 Y) const
{
	return X >= 0 && X < Rows && Y >= 0 && Y < Cols;
}

//NEW STUFFS

void ACellAuto::Pathgen()
{
	TArray<TArray<bool>> Visited;
	Visited.SetNum(Rows);
	for (int32 i = 0; i < Rows; ++i)
	{
		Visited[i].Init(false, Cols);
	}

	//Start from a random point
	int32 StartX = FMath::RandRange(0, Rows - 1);
	int32 StartY = FMath::RandRange(0, Cols - 1);

	CarvePath(StartX, StartY, Visited);
}

void ACellAuto::CarvePath(int32 X, int32 Y, TArray<TArray<bool>>& Visited)
{
	//Out of bounds or already visited
	if (!IsInBounds(X, Y) || Visited[X][Y] || !Grid[X][Y])
	{
		return;
	}

	//Mark cell as visited and carve the path
	Visited[X][Y] = true;
	Grid[X][Y] = false; // Make this cell a pathway

	//Randomize directions for more natural paths
	TArray<FIntPoint> Directions = { FIntPoint(0, 1), FIntPoint(1, 0), FIntPoint(0, -1), FIntPoint(-1, 0) };
	for (int32 i = 0; i < Directions.Num(); ++i)
	{
		int32 SwapIndex = FMath::RandRange(0, Directions.Num() - 1);
		Directions.Swap(i, SwapIndex);
	}

	//Visit neighbors in random order
	for (const FIntPoint& Dir : Directions)
	{
		CarvePath(X + Dir.X, Y + Dir.Y, Visited);
	}
}

TArray<TArray<FIntPoint>> ACellAuto::FindRegions()
{
	TArray<TArray<FIntPoint>> Regions;
	TArray<TArray<bool>> Visited;
	Visited.SetNum(Rows);

	for (int32 i = 0; i < Rows; ++i)
	{
		Visited[i].Init(false, Cols);
	}

	//function for flood fill?
	auto FloodFill = [&](int32 StartX, int32 StartY) -> TArray<FIntPoint>
	{
		TArray<FIntPoint> Region;
		TArray<FIntPoint> Stack;
		Stack.Push(FIntPoint(StartX, StartY));

		while (Stack.Num() > 0)
		{
			FIntPoint Cell = Stack.Pop();

			int32 X = Cell.X;
			int32 Y = Cell.Y;

			if (!IsInBounds(X, Y) || Visited[X][Y] || Grid[X][Y])
			{
				continue;
			}

			//Mark as visited and add to the region
			Visited[X][Y] = true;
			Region.Add(Cell);

			//Add neighbors
			Stack.Push(FIntPoint(X + 1, Y));
			Stack.Push(FIntPoint(X - 1, Y));
			Stack.Push(FIntPoint(X, Y + 1));
			Stack.Push(FIntPoint(X, Y - 1));
		}

		return Region;
	};

	//Find all regions
	for (int32 i = 0; i < Rows; ++i)
	{
		for (int32 j = 0; j < Cols; ++j)
		{
			//Unvisited pathway
			if (!Visited[i][j] && !Grid[i][j])
			{
				Regions.Add(FloodFill(i, j));
			}
		}
	}

	return Regions;
}

void ACellAuto::ConnectRegions(const TArray<TArray<FIntPoint>>& Regions)
{
	//Already connected
	if (Regions.Num() < 2) return;

	for (int32 i = 1; i < Regions.Num(); ++i)
	{
		//Get first cell in each region
		FIntPoint RegionA = Regions[i - 1][0];
		FIntPoint RegionB = Regions[i][0];

		//Create a corridor between the regions
		int32 X1 = RegionA.X;
		int32 Y1 = RegionA.Y;
		int32 X2 = RegionB.X;
		int32 Y2 = RegionB.Y;

		//horizontal corridor
		for (int32 X = FMath::Min(X1, X2); X <= FMath::Max(X1, X2); ++X)
		{
			//Make it a pathway
			Grid[X][Y1] = false;
		}

		//vertical corridor
		for (int32 Y = FMath::Min(Y1, Y2); Y <= FMath::Max(Y1, Y2); ++Y)
		{
			//Make it a pathway
			Grid[X2][Y] = false;
		}
	}
}

//asset spawning algorithm (Hybrid) 
void ACellAuto::SpawnRandomAsset(FVector Location)
{
	if (!GetWorld() || AssetArray.Num() == 0) return;

	int32 RandomIndex = FMath::RandRange(0, AssetArray.Num() - 1);
	TSubclassOf<AActor> SelectedAsset = AssetArray[RandomIndex];

	//ensure the selected asset is valid before spawning
	if (SelectedAsset)
	{
		FRotator RandomRotation = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);
		GetWorld()->SpawnActor<AActor>(SelectedAsset, Location, RandomRotation);
	}
}

void ACellAuto::NewConnectRegions(TArray<TArray<FIntPoint>>& Regions)
{
	if (Regions.Num() < 2)
	{
		//no need to connect if theres only 1 region
		return; 
	}

	//sort regions by size, biggest first, to find main region
	Regions.Sort([](const TArray<FIntPoint>& A, const TArray<FIntPoint>& B)
	{
		return A.Num() > B.Num();
	});

	//biggest region becomes the first index, others connect to it
	TArray<TArray<FIntPoint>> AllConnectedRegions;
	AllConnectedRegions.Add(Regions[0]);
	Regions.RemoveAt(0);

	//loop until all regions are connected
	while (Regions.Num() > 0)
	{
		TArray<FIntPoint> ClosestPoints = FindClosestPoints(AllConnectedRegions, Regions);

		if (ClosestPoints.Num() == 2)
		{
			//two found points to connect
			FIntPoint PointA = ClosestPoints[0];
			FIntPoint PointB = ClosestPoints[1];

			//create a corridor
			CreateCorridor(PointA, PointB);

			//find which region point b belonged to, add it to the main group then remove it from the list we need to connect still
			for (int32 i = Regions.Num() - 1; i >= 0; --i)
			{
				if (Regions[i].Contains(PointB))
				{
					AllConnectedRegions.Add(Regions[i]);
					Regions.RemoveAt(i);
					break;
				}
			}
		}
		else
		{
			//failsafe for stopping an infinite loop
			break;
		}
	}
}

TArray<FIntPoint> ACellAuto::FindClosestPoints(const TArray<TArray<FIntPoint>>& ConnectedGroup,
	const TArray<TArray<FIntPoint>>& UnconnectedGroup)
{
	FIntPoint BestPointA(0, 0);
	FIntPoint BestPointB(0, 0);
	float MinDistanceSq = -1.f;
	bool bConnectionFound = false;

	//iterate through already-connected region
	for (const TArray<FIntPoint>& ConnectedRegion : ConnectedGroup)
	{
		//iterate through every unconnected region
		for (const TArray<FIntPoint>& UnconnectedRegion : UnconnectedGroup)
		{
			//iterate through every tile in both regions to find the closest pair
			for (const FIntPoint& PointA : ConnectedRegion)
			{
				for (const FIntPoint& PointB : UnconnectedRegion)
				{
					float DistSq = FVector::DistSquared(FVector(PointA.X, PointA.Y, 0), FVector(PointB.X, PointB.Y, 0));
					if (DistSq < MinDistanceSq || !bConnectionFound)
					{
						MinDistanceSq = DistSq;
						BestPointA = PointA;
						BestPointB = PointB;
						bConnectionFound = true;
					}
				}
			}
		}
	}

	TArray<FIntPoint> Result;
	if (bConnectionFound)
	{
		Result.Add(BestPointA);
		Result.Add(BestPointB);
	}
    
	// Return empty array if no points were found
	return Result;
}

void ACellAuto::CreateCorridor(FIntPoint PointA, FIntPoint PointB)
{
	int32 x1 = PointA.X;
	int32 y1 = PointA.Y;
	int32 x2 = PointB.X;
	int32 y2 = PointB.Y;

	int32 dx = FMath::Abs(x2 - x1);
	int32 dy = -FMath::Abs(y2 - y1);
	int32 sx = (x1 < x2) ? 1 : -1;
	int32 sy = (y1 < y2) ? 1 : -1;
	int32 err = dx + dy;
    
	int32 CorridorRadius = 1; //change this this value for thicker tunnels

	while (true)
	{
		//carve out a square of tiles at the current point to create a corridor
		for (int32 x = -CorridorRadius; x <= CorridorRadius; ++x)
		{
			for (int32 y = -CorridorRadius; y <= CorridorRadius; ++y)
			{
				if (IsInBounds(x1 + x, y1 + y))
				{
					Grid[x1 + x][y1 + y] = false; //set to floor
				}
			}
		}

		if (x1 == x2 && y1 == y2)
		{
			break; //reached the end point
		}

		int32 e2 = 2 * err;
		if (e2 >= dy)
		{
			err += dy;
			x1 += sx;
		}
		if (e2 <= dx)
		{
			err += dx;
			y1 += sy;
		}
	}
}

