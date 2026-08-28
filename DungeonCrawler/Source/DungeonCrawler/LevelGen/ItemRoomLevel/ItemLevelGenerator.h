// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemLevelGenerator.generated.h"

enum class ERoomType : uint8;
class AItemRoomBase;

// Data for each rooms structure
USTRUCT(BlueprintType)
struct FRoomData
{
	GENERATED_BODY()

	FIntPoint GridCoordinate;
	ERoomType RoomType;
    
	// Which doors are open, a touch sloppy by me
	bool bHasNorthDoor = false;
	bool bHasSouthDoor = false;
	bool bHasEastDoor = false;
	bool bHasWestDoor = false;

	FRoomData() {}
	FRoomData(FIntPoint Coord, ERoomType Type) : GridCoordinate(Coord), RoomType(Type) {}
};

UCLASS()
class DUNGEONCRAWLER_API AItemLevelGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItemLevelGenerator();

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Generation")
	void GenerateLevel();

	void GenerateDataMap();
	void AssignSpecialRooms();
	void SpawnLevelComponents();

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	int32 MaxRooms = 15;

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	float RoomSize = 2000.0f;

	UPROPERTY(EditAnywhere, Category = "Dungeon Settings")
	TSubclassOf<AItemRoomBase> RoomClass;

	TMap<FIntPoint, FRoomData> DataMap;
};
