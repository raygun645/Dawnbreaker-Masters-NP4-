// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemRoomBase.h"


// Sets default values
AItemRoomBase::AItemRoomBase()
{
	PrimaryActorTick.bCanEverTick = false;

	// Initialise mesh components
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Floor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor"));
	Floor->SetupAttachment(Root);

	NorthWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NorthWall"));
	NorthWall->SetupAttachment(Root);

	SouthWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SouthWall"));
	SouthWall->SetupAttachment(Root);

	EastWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EastWall"));
	EastWall->SetupAttachment(Root);

	WestWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WestWall"));
	WestWall->SetupAttachment(Root);
	
	// Add the centre point
	CenterSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("CenterSpawnPoint"));
	CenterSpawnPoint->SetupAttachment(RootComponent);
	// Raw position, its changed in the editor anyway, raised so it doesnt overlap with ground
	CenterSpawnPoint->SetRelativeLocation(FVector(200.0f, 200.0f, 50.0f));
}

void AItemRoomBase::SetDoors(bool bNorth, bool bSouth, bool bEast, bool bWest)
{
	if (DoorMesh)
	{
		// if a door is meant to exist, swap the existing mesh for the door
		if (bNorth && NorthWall)
		{
			NorthWall->SetStaticMesh(DoorMesh);
		}
		if (bSouth && SouthWall)
		{
			SouthWall->SetStaticMesh(DoorMesh);
		}
		if (bEast && EastWall)
		{
			EastWall->SetStaticMesh(DoorMesh);
		}
		if (bWest && WestWall)
		{
			WestWall->SetStaticMesh(DoorMesh);
		}
	}
}

void AItemRoomBase::InitialiseRoomContents(ERoomType InRoomType)
{
	// get the room type from function and set our room to use that type
    RoomType = InRoomType;
    UWorld* World = GetWorld();
    if (!World) return;

	// Spawn params, subject to change
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

	// swich case on the specific room type
    switch (RoomType)
    {
    	// standard room
        case ERoomType::Normal:
        {
            // Spawn random enemies at spawn points
            if (EnemyClasses.Num() > 0)
            {
            	// Get every scene component in our bp
            	TArray<USceneComponent*> AllComponents;
            	GetComponents<USceneComponent>(AllComponents);

            	// trying a different approach for spawning things, cycles through preset points for each room
            	for (USceneComponent* Comp : AllComponents)
            	{
            		// Enemy spawn scene comps have tag, couldn't add them to the array manually
            		if (Comp->ComponentHasTag(FName("EnemySpawn")))
            		{
            			// if random bool is true, spawn enemy
            			if (FMath::RandBool())
            			{
            				int32 RandomEnemy = FMath::RandRange(0, EnemyClasses.Num() - 1);
            				GetWorld()->SpawnActor<AActor>(EnemyClasses[RandomEnemy], Comp->GetComponentLocation(), Comp->GetComponentRotation(), SpawnParams);
            			}
            		}
            		
            		// exact same thing but for basic loot points
            		if (Comp->ComponentHasTag(FName("BasicLoot")))
            		{
            			if (FMath::RandBool())
            			{
            				int32 RandomItem = FMath::RandRange(0, BasicLootClasses.Num() - 1);
            				GetWorld()->SpawnActor<AActor>(BasicLootClasses[RandomItem], Comp->GetComponentLocation(), Comp->GetComponentRotation(), SpawnParams);
            			}
            		}
            	}
            }
            break;
        }

    	// treasure room
        case ERoomType::Item:
        {
            // Spawn an item using the centre point as a location (Could tweak this to be a pedestal)
            if (PassiveItemClasses.Num() > 0 && CenterSpawnPoint)
            {
                int32 RandomItem = FMath::RandRange(0, PassiveItemClasses.Num() - 1);
                World->SpawnActor<AActor>(PassiveItemClasses[RandomItem], CenterSpawnPoint->GetComponentLocation(), CenterSpawnPoint->GetComponentRotation(), SpawnParams);
            }
            break;
        }

        case ERoomType::Start:
        {
        	//added this offset to the portal doesnt clip through the floor
        	FVector ZOffset = FVector(0.0f, 0.0f, 250.0f);
        	World->SpawnActor<AActor>(StartRoomPortal, CenterSpawnPoint->GetComponentLocation() + ZOffset, CenterSpawnPoint->GetComponentRotation(), SpawnParams);
            break;
        }
    }
}

