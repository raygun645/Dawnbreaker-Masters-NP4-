// Fill out your copyright notice in the Description page of Project Settings.


#include "CellAuto.h"
#include "Components/CapsuleComponent.h"
#include "DungeonCrawler/AssetGen/WeaponGenerator.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"


class UNavigationSystemV1;

ACellAuto::ACellAuto()
{
	PrimaryActorTick.bCanEverTick = true;

	//create HISM components
	WallHISM = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("WallHISM"));
	WallHISM->SetupAttachment(RootComponent); 

	FloorHISM = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("FloorHISM"));
	FloorHISM->SetupAttachment(RootComponent);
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

	static float Timer = 0.f;
	Timer += DeltaTime;
	if (Timer >= 0.5f)
	{
		// Update dormancy every half second
		UpdateEnemyDormancy();
		Timer = 0.f;
	}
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

	TArray<TArray<FIntPoint>> Regions = FindRegions();

	//new trial algorithm
	NewConnectRegions(Regions);

	//place start and end rooms 
	PlaceStartAndEndRooms();

	//create outer wall
	CreateOuterWall();
	
	//Seed the generation
	FRandomStream RandomStream;
	if (Seed == 0)
	{
		Seed = FMath::Rand();
	}
	RandomStream.Initialize(Seed);
	UE_LOG(LogTemp, Warning, TEXT("Random Seed: %i"), Seed);
}

void ACellAuto::DisplayMap()
{
	UWorld* World = GetWorld();
	if (!World) return;
	
	FVector TileSize = FVector(100.f, 100.f, 0.f);
	
	//fix for spacing
	if (WallMesh)
	{
		// Spawn temp actor to measure
		AActor* GridTempWall = World->SpawnActor<AActor>(WallMesh, FVector::ZeroVector, FRotator::ZeroRotator);
		if (GridTempWall)
		{
			FVector Origin, BoxExtents;
			GridTempWall->GetActorBounds(false, Origin, BoxExtents);
			TileSize = BoxExtents * 2.0f;
			GridTempWall->Destroy();
		}
	}

	//clear instances to catch any extras
	if (WallHISM) WallHISM->ClearInstances();
	if (FloorHISM) FloorHISM->ClearInstances();

	FVector GridSpawnLocation;
	FRotator GridSpawnRotation = FRotator::ZeroRotator;
	FVector InstanceScale = FVector(5.f, 5.f, 5.f); //using scale of the old walls
	

		for (int32 i = 0; i < Rows; ++i)
		{
			for (int32 j = 0; j < Cols; ++j)
			{
				GridSpawnLocation = FVector(i * TileSize.X, j * TileSize.Y, 0.f);

				if (Grid[i][j])
				{
					//Wall instance
					FTransform WallTransform(GridSpawnRotation, GridSpawnLocation, InstanceScale);
					WallHISM->AddInstance(WallTransform);
				}
				else
				{
					//floor instance + tested offset vector
					FVector FloorMeshOffset = FVector(250.f,250.f,0.f);
					FTransform FloorTransform(GridSpawnRotation, GridSpawnLocation + FloorMeshOffset, InstanceScale);
					FloorHISM->AddInstance(FloorTransform);

					//is the point in the start room
					if (StartRoomRect.Contains(FIntPoint(i, j)))
					{
						if (FMath::FRand() < ObjectSpawnChance)
						{
							// spawn start room assets (aka just weapons and items)
							SpawnStartRoomAssets(GridSpawnLocation);
						}
					}
					else if (FMath::FRand() < ObjectSpawnChance) 
					{
						// spawn items for every other room
						SpawnRandomAsset(GridSpawnLocation);
					}
				}
			}
		}
	

		//calculate world location for the start point
		if (StartPoint != FIntPoint::ZeroValue && PlayerStartActor)
		{
			FVector StartSpawnLocation = FVector(StartPoint.X * TileSize.X, StartPoint.Y * TileSize.Y, 0.f); 
			PlayerSpawnTransform = FTransform(FRotator::ZeroRotator, StartSpawnLocation);
		}

		//calculate world location for the end point
		if (EndPoint != FIntPoint::ZeroValue && EndGoalActor)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();
			
			FVector EndSpawnLocation = FVector(EndPoint.X * TileSize.X, EndPoint.Y * TileSize.Y, 220.f); //220 for portal height
			World->SpawnActor<AActor>(EndGoalActor, EndSpawnLocation, FRotator::ZeroRotator, SpawnParams);
		}
	
	//calculate world location for the passive point
	if (PassivePoint != FIntPoint::ZeroValue && PassiveRoomActor)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
			
		FVector PortalSpawnLocation = FVector(PassivePoint.X * TileSize.X, PassivePoint.Y * TileSize.Y, 220.f); //220 for portal height
		World->SpawnActor<AActor>(PassiveRoomActor, PortalSpawnLocation, FRotator::ZeroRotator, SpawnParams);
	}

		OnLevelReady.Broadcast();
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

//asset spawning algorithm (Hybrid) 
void ACellAuto::SpawnRandomAsset(FVector Location)
{
	if (!GetWorld() || MainLevelAssetArray.Num() == 0) return;

	int32 RandomIndex = FMath::RandRange(0, MainLevelAssetArray.Num() - 1);
	TSubclassOf<AActor> SelectedAsset = MainLevelAssetArray[RandomIndex];
	FActorSpawnParameters SpawnParameters;
	//added params to hopefully stop wall spawning
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

	//ensure the selected asset is valid before spawning
	if (SelectedAsset)
	{
		FVector SpawnLocation = Location;
		FRotator RandomRotation = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);

		//Enemy check for offset fix adn spawning
		if (SelectedAsset->IsChildOf(ACharacter::StaticClass()))
		{
			ACharacter* Enemy = Cast<ACharacter>(SelectedAsset.GetDefaultObject());
			if (Enemy)
			{
				// test for enemy spawn optimisation
				FEnemySpawnData NewEnemy;
				NewEnemy.EnemyLocation = Location;
				NewEnemy.AssetClass = SelectedAsset;
				// half height spawn fix
				const float CapsuleHalfHeight = Enemy->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
				NewEnemy.EnemyLocation.Z += CapsuleHalfHeight;
				PendingEnemies.Add(NewEnemy);
			}
		}
		else //this isnt an enemy so spawn item or weapon, each has a different offset for Z
		{
			// is it a weapon
			if (SelectedAsset->IsChildOf(AWeaponGenerator::StaticClass()))
			{
				SpawnLocation.Z += 50;
			}
			else // its an item
			{
				SpawnLocation.Z += 3;
			}
			
			GetWorld()->SpawnActor<AActor>(SelectedAsset, SpawnLocation, RandomRotation, SpawnParameters);
		}
		
	}
}

//asset spawner for start room (Exact same as above without offset for enemy spawn because no enemies in spawn)
void ACellAuto::SpawnStartRoomAssets(FVector Location)
{
	if (!GetWorld() || StartRoomAssetArray.Num() == 0) return;

	int32 RandomIndex = FMath::RandRange(0, StartRoomAssetArray.Num() - 1);
	TSubclassOf<AActor> SelectedAsset = StartRoomAssetArray[RandomIndex];

	//ensure the selected asset is valid before spawning
	if (SelectedAsset)
	{
		FVector SpawnLocation = Location;
		SpawnLocation.Z += 50;
		FRotator RandomRotation = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);
		GetWorld()->SpawnActor<AActor>(SelectedAsset, SpawnLocation, RandomRotation);
	}
}


#pragma region //new system for pathgen

TArray<TArray<FIntPoint>> ACellAuto::FindRegions()
{
	TArray<TArray<FIntPoint>> Regions;
	TArray<TArray<bool>> Visited;
	Visited.SetNum(Rows);

	for (int32 i = 0; i < Rows; ++i)
	{
		Visited[i].Init(false, Cols);
	}

	//function for flood fill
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

//carves corridors using Bresenham's Line Algorithm.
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
    
	int32 CorridorRadius = 1; //change this this value for thicker tunnels (Make this variable)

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
#pragma endregion

//finds the point in a given region that is farthest away from the start point for the end room, uses BFS (Breadth-first search) algorithm
FIntPoint ACellAuto::FindFarthestPoint(const FIntPoint& Start, const TArray<FIntPoint>& Region)
{
	//TSets provide fast lookups to check if a tile is in our target region.
	TSet<FIntPoint> RegionSet{Region};
	TArray<FIntPoint> Queue;
	TSet<FIntPoint> Visited;

	FIntPoint FarthestPoint = Start;

	if (RegionSet.Contains(Start))
	{
		Queue.Add(Start);
		Visited.Add(Start);
	}

	int32 Head = 0;
	while(Head < Queue.Num())
	{
		FIntPoint Current = Queue[Head++];
		FarthestPoint = Current; //updated each time, ending on one of the last nodes found.

		const FIntPoint Directions[] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0} };
		for (const FIntPoint& Dir : Directions)
		{
			FIntPoint Neighbor = Current + Dir;
			//check if the neighbor is part of our main region and hasn't been visited yet.
			if (RegionSet.Contains(Neighbor) && !Visited.Contains(Neighbor))
			{
				Visited.Add(Neighbor);
				Queue.Add(Neighbor);
			}
		}
	}

	return FarthestPoint;
}

//kinda works but really needs refining
void ACellAuto::PlaceStartAndEndRooms()
{
	//make sure we have prefabs to use.
	if (RoomPrefabs.Num() == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("No RoomPrefabs assigned! Cannot place start/end rooms."));
		return;
	}

	TArray<TArray<FIntPoint>> AllFloorRegions = FindRegions();
	if (AllFloorRegions.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No floor regions found to place rooms in."));
		return;
	}
    
	AllFloorRegions.Sort([](const TArray<FIntPoint>& A, const TArray<FIntPoint>& B)
	{
		return A.Num() > B.Num();
	});

	TArray<FIntPoint>& MainRegion = AllFloorRegions[0];

	//find both anchor points before stamping any prefabs.
	FIntPoint RandomPointInRegion = MainRegion[FMath::RandRange(0, MainRegion.Num() - 1)];
	FIntPoint StartRoomAnchor = FindFarthestPoint(RandomPointInRegion, MainRegion);
	FIntPoint EndRoomAnchor = FindFarthestPoint(StartRoomAnchor, MainRegion);
	FIntPoint PassiveRoomAnchor = FindFarthestPoint(EndRoomAnchor, MainRegion);
	
	//select first index of array for start room
	const URoomPrefabDataAsset* StartPrefabData = RoomPrefabs[0];
    if (!StartPrefabData) return; //failsafe
	
    const FRoomPrefab& StartPrefab = StartPrefabData->Prefab;
    int32 StartRoomWidth = StartPrefab.GetWidth();
    int32 StartRoomHeight = StartPrefab.GetHeight();

    //calculate and clamp its position.
    FIntPoint StartRoomTopLeft(StartRoomAnchor.X - StartRoomWidth - 2, StartRoomAnchor.Y - (StartRoomHeight / 2));
    StartRoomTopLeft.X = FMath::Clamp(StartRoomTopLeft.X, 1, Rows - StartRoomWidth - 1);
    StartRoomTopLeft.Y = FMath::Clamp(StartRoomTopLeft.Y, 1, Cols - StartRoomHeight - 1);

	//added lines for start room rect for enemy spawn fix (aka set the rectangle to be the room size)
	StartRoomRect = FIntRect(StartRoomTopLeft.X, StartRoomTopLeft.Y, StartRoomTopLeft.X + StartRoomWidth, StartRoomTopLeft.Y + StartRoomHeight);
	
    //stamp it onto the grid and connect it.
    StampPrefab(StartRoomTopLeft, StartPrefab);
    StartPoint = FIntPoint(StartRoomTopLeft.X + StartRoomWidth / 2, StartRoomTopLeft.Y + StartRoomHeight / 2);
    CreateCorridor(StartRoomAnchor, StartPoint);


	//select second index of array for end room
    const URoomPrefabDataAsset* EndPrefabData = RoomPrefabs[1];
    if (!EndPrefabData) return; //failsafe
	
    const FRoomPrefab& EndPrefab = EndPrefabData->Prefab;
    int32 EndRoomWidth = EndPrefab.GetWidth();
    int32 EndRoomHeight = EndPrefab.GetHeight();
    
    //calculate and clamp its position.
    FIntPoint EndRoomTopLeft(EndRoomAnchor.X + 2, EndRoomAnchor.Y - (EndRoomHeight / 2));
    EndRoomTopLeft.X = FMath::Clamp(EndRoomTopLeft.X, 1, Rows - EndRoomWidth - 1);
    EndRoomTopLeft.Y = FMath::Clamp(EndRoomTopLeft.Y, 1, Cols - EndRoomHeight - 1);
    
    //stamp it onto the grid and connect it.
    StampPrefab(EndRoomTopLeft, EndPrefab);
    EndPoint = FIntPoint(EndRoomTopLeft.X + EndRoomWidth / 2, EndRoomTopLeft.Y + EndRoomHeight / 2);
    CreateCorridor(EndRoomAnchor, EndPoint);
	
	//select third index of array for passive item portal
	const URoomPrefabDataAsset* PassivePrefabData = RoomPrefabs[2];
	if (!PassivePrefabData) return; //failsafe
	
	const FRoomPrefab& PassivePrefab = PassivePrefabData->Prefab;
	int32 PassiveRoomWidth = PassivePrefab.GetWidth();
	int32 PassiveRoomHeight = PassivePrefab.GetHeight();
    
	//calculate and clamp its position.
	FIntPoint PassiveRoomTopLeft(PassiveRoomAnchor.X + 2, PassiveRoomAnchor.Y - (PassiveRoomHeight / 2));
	EndRoomTopLeft.X = FMath::Clamp(PassiveRoomTopLeft.X, 1, Rows - PassiveRoomWidth - 1);
	EndRoomTopLeft.Y = FMath::Clamp(PassiveRoomTopLeft.Y, 1, Cols - PassiveRoomHeight - 1);
    
	//stamp it onto the grid and connect it.
	StampPrefab(PassiveRoomTopLeft, PassivePrefab);
	PassivePoint = FIntPoint(PassiveRoomTopLeft.X + PassiveRoomWidth / 2, PassiveRoomTopLeft.Y + PassiveRoomHeight / 2);
	CreateCorridor(PassiveRoomAnchor, PassivePoint);
}


void ACellAuto::StampPrefab(const FIntPoint& TopLeft, const FRoomPrefab& Prefab)
{
	int32 PrefabHeight = Prefab.GetHeight();
	int32 PrefabWidth = Prefab.GetWidth();

	for (int32 y = 0; y < PrefabHeight; ++y)
	{
		const FString& RowString = Prefab.Rows[y];
		for (int32 x = 0; x < PrefabWidth; ++x)
		{
			if (IsInBounds(TopLeft.X + x, TopLeft.Y + y))
			{
				//read the characters from the string. 1 = wall, anything else = floor.
				bool bIsWall = (RowString[x] == '1');
				Grid[TopLeft.X + x][TopLeft.Y + y] = bIsWall;
			}
		}
	}
}

void ACellAuto::CreateOuterWall()
{
	for (int32 i = 0; i < Rows; ++i)
	{
		for (int32 j = 0; j < Cols; ++j)
		{
			//check if the cell is on any of the four borders.
			if (i == 0 || i == Rows - 1 || j == 0 || j == Cols - 1)
			{
				Grid[i][j] = true; //set to wall.
			}
		}
	}
}

void ACellAuto::UpdateEnemyDormancy()
{
	// Get player
	APawn* PlayerPawn = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (!PlayerPawn) return;

	FVector PlayerLocation = PlayerPawn->GetActorLocation();

	// for each pending enemy check the distance
	for (FEnemySpawnData& EnemyData : PendingEnemies)
	{
		float DistSq = FVector::DistSquared(PlayerLocation, EnemyData.EnemyLocation);

		// should be awake?
		if (DistSq < FMath::Square(ActivationRadius))
		{
			if (!EnemyData.bHasSpawned)
			{
				FActorSpawnParameters Params;
				Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
				
				EnemyData.SpawnedInstance = GetWorld()->SpawnActor<AActor>(EnemyData.AssetClass, EnemyData.EnemyLocation, FRotator::ZeroRotator, Params);
				EnemyData.bHasSpawned = true;
			}
		}

		//Removed due to issues with dead enemies respawning
		
		// should be sleeping? (Despawn if player leaves, may change)
		// else if (EnemyData.bHasSpawned && EnemyData.SpawnedInstance)
		// {
		// 	EnemyData.SpawnedInstance->Destroy();
		// 	EnemyData.SpawnedInstance = nullptr;
		// 	EnemyData.bHasSpawned = false;
		// }
	}
}

#pragma region //old path gen method just in case
/*void ACellAuto::Pathgen()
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
}*/
#pragma endregion




