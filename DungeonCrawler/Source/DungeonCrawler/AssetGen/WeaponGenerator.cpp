// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponGenerator.h"


// Sets default values
AWeaponGenerator::AWeaponGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Default root
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Attach the core to the root
	WeaponMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMeshComponent->SetupAttachment(RootComponent);
	SetActorEnableCollision(true);
	
	Tags.Add(FName("Weapon"));
}

void AWeaponGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// generate meshes
	GenerateWeaponMesh();
	GenerateBarrelMesh();
	GenerateScopeMesh();
	GenerateGripMesh();
	GenerateMagMesh();
	GenerateStockMesh();

	// Get the stats for each part and store 
	Stats = GetWepStats();
	
}

void AWeaponGenerator::GenerateWeaponMesh()
{
	if (WeaponMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, WeaponMeshes.Num() - 1);
		WeaponMeshComponent->SetSkeletalMesh(WeaponMeshes[RandomIndex]);
	}
}

void AWeaponGenerator::GenerateBarrelMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (BarrelMeshComponent)
	{
		BarrelMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	BarrelMeshComponent = NewObject<USkeletalMeshComponent>(this);
	BarrelMeshComponent->RegisterComponent();
	BarrelMeshComponent->AttachToComponent(WeaponMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("Socket_Barrel"));
	
	if (BarrelMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, BarrelMeshes.Num() - 1);
		BarrelMeshComponent->SetSkeletalMesh(BarrelMeshes[RandomIndex]);
		
	}
}

void AWeaponGenerator::GenerateScopeMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (ScopeMeshComponent)
	{
		ScopeMeshComponent->DestroyComponent();
	}
	
	//creates, registers and attaches the inital scope
	ScopeMeshComponent = NewObject<USkeletalMeshComponent>(this);
	ScopeMeshComponent->RegisterComponent();
	ScopeMeshComponent->AttachToComponent(WeaponMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("Socket_Scope"));
	
	if (ScopeMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, ScopeMeshes.Num() - 1);
		ScopeMeshComponent->SetSkeletalMesh(ScopeMeshes[RandomIndex]);
		
	}
}

void AWeaponGenerator::GenerateGripMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (GripMeshComponent)
	{
		GripMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	GripMeshComponent = NewObject<USkeletalMeshComponent>(this);
	GripMeshComponent->RegisterComponent();
	GripMeshComponent->AttachToComponent(WeaponMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("Socket_Grip"));
	
	if (GripMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, GripMeshes.Num() - 1);
		GripMeshComponent->SetSkeletalMesh(GripMeshes[RandomIndex]);
		
	}
}

void AWeaponGenerator::GenerateMagMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (MagMeshComponent)
	{
		MagMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	MagMeshComponent = NewObject<USkeletalMeshComponent>(this);
	MagMeshComponent->RegisterComponent();
	MagMeshComponent->AttachToComponent(WeaponMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("Socket_Mag"));
	
	if (MagMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, MagMeshes.Num() - 1);
		MagMeshComponent->SetSkeletalMesh(MagMeshes[RandomIndex]);
		
	}
}

void AWeaponGenerator::GenerateStockMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (StockMeshComponent)
	{
		StockMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	StockMeshComponent = NewObject<USkeletalMeshComponent>(this);
	StockMeshComponent->RegisterComponent();
	StockMeshComponent->AttachToComponent(WeaponMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("Socket_Stock"));
	
	if (StockMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, StockMeshes.Num() - 1);
		StockMeshComponent->SetSkeletalMesh(StockMeshes[RandomIndex]);
		
	}
}

FWeaponStats AWeaponGenerator::GetWepStats() const
{
	FWeaponStats FinalStats;
	
	if (WeaponMeshComponent && WeaponMeshComponent->SkeletalMesh && WeaponStatsMap.Contains(WeaponMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + WeaponStatsMap[WeaponMeshComponent->SkeletalMesh];		
	}
	if (BarrelMeshComponent && BarrelMeshComponent->SkeletalMesh && BarrelStatsMap.Contains(BarrelMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + BarrelStatsMap[BarrelMeshComponent->SkeletalMesh];		
	}
	if (ScopeMeshComponent && ScopeMeshComponent->SkeletalMesh && ScopeStatsMap.Contains(ScopeMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + ScopeStatsMap[ScopeMeshComponent->SkeletalMesh];		
	}
	if (GripMeshComponent && GripMeshComponent->SkeletalMesh && GripStatsMap.Contains(GripMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + GripStatsMap[GripMeshComponent->SkeletalMesh];		
	}
	if (MagMeshComponent && MagMeshComponent->SkeletalMesh && MagStatsMap.Contains(MagMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + MagStatsMap[MagMeshComponent->SkeletalMesh];		
	}
	if (StockMeshComponent && StockMeshComponent->SkeletalMesh && StockStatsMap.Contains(StockMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + StockStatsMap[StockMeshComponent->SkeletalMesh];		
	}

	// Generate knockback based on damage, 50 is placeholder for now
	FinalStats.KnockbackForce = 50 * FinalStats.Damage;
	
	return FinalStats;
}

void AWeaponGenerator::SetWeaponActive(bool IsActive)
{
	SetActorHiddenInGame(!IsActive);
	// basic for now but if i add effects to each weapon i need to turn them off and on here
}



