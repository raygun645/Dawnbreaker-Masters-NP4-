// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponGeneratorV2.h"


// Sets default values
AWeaponGeneratorV2::AWeaponGeneratorV2()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Default root
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Attach the core to the root
	HandleMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	HandleMeshComponent->SetupAttachment(RootComponent);
	SetActorEnableCollision(true);
	
	Tags.Add(FName("Weapon"));
}

FWeaponStatsV2 AWeaponGeneratorV2::GetWeaponStats() const
{
	FWeaponStatsV2 FinalStats;
	
	if (HandleMeshComponent && HandleMeshComponent->GetStaticMesh() && HandleStatsMap.Contains(HandleMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + HandleStatsMap[HandleMeshComponent->GetStaticMesh()];		
	}
	if (HeadMeshComponent && HeadMeshComponent->GetStaticMesh() && HeadStatsMap.Contains(HeadMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + HeadStatsMap[HeadMeshComponent->GetStaticMesh()];		
	}
	if (HiltMeshComponent && HiltMeshComponent->GetStaticMesh() && HiltStatsMap.Contains(HiltMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + HiltStatsMap[HiltMeshComponent->GetStaticMesh()];		
	}
	if (BladeGripMeshComponent && BladeGripMeshComponent->GetStaticMesh() && BladeGripStatsMap.Contains(BladeGripMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + BladeGripStatsMap[BladeGripMeshComponent->GetStaticMesh()];		
	}
	if (PommelMeshComponent && PommelMeshComponent->GetStaticMesh() && PommelStatsMap.Contains(PommelMeshComponent->GetStaticMesh()))
	{
		FinalStats = FinalStats + PommelStatsMap[PommelMeshComponent->GetStaticMesh()];		
	}
	
	// Generate knockback based on damage, 50 is placeholder for now
	FinalStats.KnockbackForce = 50 * FinalStats.Damage;
	
	return FinalStats;
}

void AWeaponGeneratorV2::SetWeaponActive(bool IsActive)
{
	SetActorHiddenInGame(!IsActive);
	// basic for now but if i add effects to each weapon i need to turn them off and on here
}

void AWeaponGeneratorV2::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	// generate meshes
	GenerateWeaponHandleMesh();
	GenerateHeadMesh();
	GenerateHiltMesh();
	GenerateGripMesh();
	GeneratePommelMesh();

	// Get the stats for each part and store 
	Stats = GetWeaponStats();
}

void AWeaponGeneratorV2::GenerateWeaponHandleMesh()
{
	if (HandleMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, HandleMeshes.Num() - 1);
		HandleMeshComponent->SetStaticMesh(HandleMeshes[RandomIndex]);
	}
}

void AWeaponGeneratorV2::GenerateHeadMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (HeadMeshComponent)
	{
		HeadMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	HeadMeshComponent = NewObject<UStaticMeshComponent>(this);
	HeadMeshComponent->RegisterComponent();
	HeadMeshComponent->AttachToComponent(HandleMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT(""));
	
	if (HeadMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, HeadMeshes.Num() - 1);
		HeadMeshComponent->SetStaticMesh(HeadMeshes[RandomIndex]);
		
	}
}

void AWeaponGeneratorV2::GenerateHiltMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (HiltMeshComponent)
	{
		HiltMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	HiltMeshComponent = NewObject<UStaticMeshComponent>(this);
	HiltMeshComponent->RegisterComponent();
	HiltMeshComponent->AttachToComponent(HandleMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT(""));
	
	if (HiltMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, HiltMeshes.Num() - 1);
		HiltMeshComponent->SetStaticMesh(HiltMeshes[RandomIndex]);
		
	}
}

void AWeaponGeneratorV2::GenerateGripMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (BladeGripMeshComponent)
	{
		BladeGripMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	BladeGripMeshComponent = NewObject<UStaticMeshComponent>(this);
	BladeGripMeshComponent->RegisterComponent();
	BladeGripMeshComponent->AttachToComponent(HandleMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT(""));
	
	if (BladeGripMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, BladeGripMeshes.Num() - 1);
		BladeGripMeshComponent->SetStaticMesh(BladeGripMeshes[RandomIndex]);
		
	}
}

void AWeaponGeneratorV2::GeneratePommelMesh()
{
	//had an issue with meshes doubling up, this stops it
	if (PommelMeshComponent)
	{
		PommelMeshComponent->DestroyComponent();
	}
	
	//this block creates, registers and attaches the barrel initially
	PommelMeshComponent = NewObject<UStaticMeshComponent>(this);
	PommelMeshComponent->RegisterComponent();
	PommelMeshComponent->AttachToComponent(HandleMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT(""));
	
	if (PommelMeshes.Num() > 0)
	{
		//exact same thing but for barrels
		int32 RandomIndex = FMath::RandRange(0, PommelMeshes.Num() - 1);
		PommelMeshComponent->SetStaticMesh(PommelMeshes[RandomIndex]);
		
	}
}


