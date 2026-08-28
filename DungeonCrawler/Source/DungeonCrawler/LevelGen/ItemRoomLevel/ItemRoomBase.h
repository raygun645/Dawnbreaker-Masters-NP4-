// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "GameFramework/Actor.h"
#include "ItemRoomBase.generated.h"

// the kind of room this can be
UENUM(BlueprintType)
enum class ERoomType : uint8
{
	Start,
	Normal,
	Item
};

UCLASS()
class DUNGEONCRAWLER_API AItemRoomBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItemRoomBase();

// Called by the generator to open doorways
	void SetDoors(bool bNorth, bool bSouth, bool bEast, bool bWest);
	
	void InitialiseRoomContents(ERoomType InRoomType);

protected:
	ERoomType RoomType;
	
	// variables for room visuals
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	USceneComponent* Root;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMeshComponent* Floor;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMeshComponent* NorthWall;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMeshComponent* SouthWall;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMeshComponent* EastWall;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMeshComponent* WestWall;
	
	// Doorway mesh to swap walls with instead of just removing them
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room Components")
	UStaticMesh* DoorMesh;
	
	//Enemies
	UPROPERTY(EditAnywhere, Category = "Room Contents")
	TArray<TSubclassOf<AActor>> EnemyClasses;

	//Passive item pedestal, spawning is handled there
	UPROPERTY(EditAnywhere, Category = "Room Contents")
	TSubclassOf<AActor> PassiveItemPedestal;

	// Basic loot items (Weapons/items)
	UPROPERTY(EditAnywhere, Category = "Room Contents")
	TArray<TSubclassOf<AActor>> BasicLootClasses;
	
	UPROPERTY(EditAnywhere, Category = "Room Contents")
	TSubclassOf<AActor> StartRoomPortal;
    
	// trying an array of specific locations rather than random points
	// array of points for enemy spawns
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room Components")
	TArray<USceneComponent*> EnemySpawnPoints;
	
	// TODO: Add points for basic items 

	// Centre point for things like boss and treasure that spawn in the centre of the room
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room Components")
	USceneComponent* CenterSpawnPoint;
};
