// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemLevelGenerator.h"

#include "ItemRoomBase.h"


// Sets default values
AItemLevelGenerator::AItemLevelGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AItemLevelGenerator::BeginPlay()
{
	Super::BeginPlay();
	
	// generate when the game starts like normal level
	GenerateLevel();
	
}

void AItemLevelGenerator::GenerateLevel()
{
	GenerateDataMap();
	AssignSpecialRooms();
	SpawnLevelComponents();
}

void AItemLevelGenerator::GenerateDataMap()
{
	// empty the data map just in case
	DataMap.Empty();
	
	// add start position to Data map and to open rooms
	FIntPoint StartPos(0, 0);
	DataMap.Add(StartPos, FRoomData(StartPos, ERoomType::Start));

	TArray<FIntPoint> OpenRooms;
	OpenRooms.Add(StartPos);

	int32 CurrentRoomCount = 1;

	// X is Forward/Back (North/South), Y is Right/Left (East/West)
	TArray<FIntPoint> Directions = {
		FIntPoint(1, 0),  // North
		FIntPoint(-1, 0), // South
		FIntPoint(0, 1),  // East
		FIntPoint(0, -1)  // West
	};

	// loop through until we reach max room count and their are no non open rooms
	while (CurrentRoomCount < MaxRooms && OpenRooms.Num() > 0)
	{
		// set current position to be a random room, then get a random direction from that room
		int32 RandomIndex = FMath::RandRange(0, OpenRooms.Num() - 1);
		FIntPoint CurrentPos = OpenRooms[RandomIndex];
		FIntPoint RandomDir = Directions[FMath::RandRange(0, 3)];
		FIntPoint NewPos = CurrentPos + RandomDir;

		// if the new position isnt already in the data map, set up a new room and connection
		if (!DataMap.Contains(NewPos))
		{
			FRoomData NewRoom(NewPos, ERoomType::Normal);
            
			// connect the doors between current and new position
			if (RandomDir == FIntPoint(1, 0)) //north
			{
				DataMap[CurrentPos].bHasNorthDoor = true;
				NewRoom.bHasSouthDoor = true;
			}
			else if (RandomDir == FIntPoint(-1, 0)) //south
			{
				DataMap[CurrentPos].bHasSouthDoor = true;
				NewRoom.bHasNorthDoor = true;
			}
			else if (RandomDir == FIntPoint(0, 1)) //east
			{
				DataMap[CurrentPos].bHasEastDoor = true;
				NewRoom.bHasWestDoor = true;
			}
			else if (RandomDir == FIntPoint(0, -1)) //west
			{
				DataMap[CurrentPos].bHasWestDoor = true;
				NewRoom.bHasEastDoor = true;
			}

			// add the new room to the data map and list of open rooms, then increase the current room count
			DataMap.Add(NewPos, NewRoom);
			OpenRooms.Add(NewPos);
			CurrentRoomCount++;
		}
	}
}

void AItemLevelGenerator::AssignSpecialRooms()
{
	TArray<FIntPoint> LeafRooms;

	//find all dead ends
	for (const auto& KVP : DataMap)
	{
		FIntPoint Pos = KVP.Key;
        
		//dont overwrite start room
		if (Pos == FIntPoint(0, 0)) continue; 

		const FRoomData& Room = KVP.Value;
        
		// Count the doors
		int32 DoorCount = 0;
		if (Room.bHasNorthDoor) DoorCount++;
		if (Room.bHasSouthDoor) DoorCount++;
		if (Room.bHasEastDoor) DoorCount++;
		if (Room.bHasWestDoor) DoorCount++;

		// If it only has 1 door, it's a dead end
		if (DoorCount == 1)
		{
			LeafRooms.Add(Pos);
		}
	}

	//item room (furthest from start)
	if (LeafRooms.Num() > 0)
	{
		int32 MaxDistance = -1;
		int32 ItemIndex = FMath::RandRange(0, LeafRooms.Num() - 1);

		for (int32 i = 0; i < LeafRooms.Num(); ++i)
		{
			// Calculate Manhattan Distance: |X| + |Y|
			int32 Dist = FMath::Abs(LeafRooms[i].X) + FMath::Abs(LeafRooms[i].Y);
            
			if (Dist > MaxDistance)
			{
				MaxDistance = Dist;
				ItemIndex = i;
			}
		}

		// Set the room type in our map
		FIntPoint ItemPos = LeafRooms[ItemIndex];
		DataMap[ItemPos].RoomType = ERoomType::Item;
	}
}

void AItemLevelGenerator::SpawnLevelComponents()
{
	if (!RoomClass || !GetWorld()) return;
	
	FVector ActorLocation = GetActorLocation();

	for (const auto& KVP : DataMap)
	{
		FIntPoint GridPos = KVP.Key;
		FRoomData RoomData = KVP.Value;

		FVector SpawnLocation(
			GridPos.X * RoomSize, 
			GridPos.Y * RoomSize, 
			0.0f
		);
		
		// added so it should spawn wherever the actor is placed rather than 0,0,0
		FVector FinalSpawnLocation = ActorLocation + SpawnLocation;

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AItemRoomBase* SpawnedRoom = GetWorld()->SpawnActor<AItemRoomBase>(RoomClass, FinalSpawnLocation, FRotator::ZeroRotator, SpawnParams);

		if (SpawnedRoom)
		{
			//open doors
			SpawnedRoom->SetDoors(
				RoomData.bHasNorthDoor, 
				RoomData.bHasSouthDoor, 
				RoomData.bHasEastDoor, 
				RoomData.bHasWestDoor
			);

			//spawn room contents
			SpawnedRoom->InitialiseRoomContents(RoomData.RoomType);
		}
	}
}


