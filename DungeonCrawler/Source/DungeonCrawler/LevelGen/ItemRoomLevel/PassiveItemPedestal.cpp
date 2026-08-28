// Fill out your copyright notice in the Description page of Project Settings.


#include "PassiveItemPedestal.h"

#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"


// Sets default values
APassiveItemPedestal::APassiveItemPedestal()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	// pedestal and spawn point
	PedestalMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(FName("PedestalMeshComponent"));
	PedestalMeshComponent->SetupAttachment(RootComponent);
	
	PassiveItemSpawnPoint = CreateDefaultSubobject<USceneComponent>(FName("PassiveItemSpawnPoint"));
	PassiveItemSpawnPoint->SetupAttachment(PedestalMeshComponent);
}

// Called when the game starts or when spawned
void APassiveItemPedestal::BeginPlay()
{
	Super::BeginPlay();
	
	//  spawn a passive item on the pedestal
	if (PassiveItemClasses.Num() > 0 && PassiveItemSpawnPoint)
	{
		FActorSpawnParameters SpawnInfo;
		SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		
		int32 RandomItem = FMath::RandRange(0, PassiveItemClasses.Num() - 1);
		GetWorld()->SpawnActor<APassiveItemBase>(PassiveItemClasses[RandomItem], PassiveItemSpawnPoint->GetComponentLocation(), PassiveItemSpawnPoint->GetComponentRotation(), SpawnInfo);
	}
	
}


