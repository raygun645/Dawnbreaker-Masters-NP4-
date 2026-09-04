// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyGenerator.h"

#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemyGenerator::AEnemyGenerator()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	// create hat and attach to socket on mesh
	ClassHatComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ClassHat"));
	ClassHatComponent->SetupAttachment(GetMesh(), "ClassHelmet");
	
	EnemyWeaponComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyWeapon"));
	EnemyWeaponComponent->SetupAttachment(GetMesh(), "Hand_R_Weapon_Enemy");
}

void AEnemyGenerator::ApplyEnemyHealthChange(float Value)
{
	//same as the player function (-Value = dmg / +value = heal)
	Stats.Health += Value;
	Stats.Health = FMath::Clamp(Stats.Health, 0, Stats.MaxHealth);

	if (Value < 0) //aka if its damage
	{
		if (HitReactionMontage)
		{
			PlayAnimMontage(HitReactionMontage, 1.0f);
		}
	}

	HealthChanged.Broadcast(Stats.Health, Stats.MaxHealth);

	if (Stats.Health <= 0)
	{
		
		UE_LOG(LogTemp, Warning, TEXT("EnemyDead!!!"));
		EnemyDeath.Broadcast();//For the UI

		IsDead = true;
		
	}
}

void AEnemyGenerator::SwordTrace_Implementation()
{
	if (AttackMontages.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, AttackMontages.Num() - 1);
		UAnimMontage* MontageToUse = AttackMontages[RandomIndex];
		EnemyAttack.Broadcast(-Stats.Damage, MontageToUse);
	}
}

void AEnemyGenerator::OnPlayerLockOn_Implementation()
{
	EnemyLockedOn.Broadcast(true);
	
	UE_LOG(LogTemp, Warning, TEXT("LOCKED-ON"));
}

void AEnemyGenerator::OnPlayerUnlock_Implementation()
{
	EnemyLockedOn.Broadcast(false);
	
	UE_LOG(LogTemp, Warning, TEXT("UNLOCKED"));
}

void AEnemyGenerator::TestBind(float CurrentHealth)
{
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), TestSound, GetActorLocation());
}

// Called when the game starts or when spawned
void AEnemyGenerator::BeginPlay()
{
	Super::BeginPlay();

	HealthChanged.Broadcast(Stats.Health, Stats.MaxHealth);
	
	// ADungeonCrawlerCharacter* PlayerTemp = Cast<ADungeonCrawlerCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), ADungeonCrawlerCharacter::StaticClass()));
	//
	// if (PlayerTemp != nullptr)
	// {
	// 	PlayerTemp->OnHeal.AddDynamic(this, &AEnemyGenerator::TestBind);
	// }
	
}

void AEnemyGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	GenerateEnemyMesh();

	//gets the stats and sets them
	FEnemyStats CombinedStats = GetEnemyStats();
	Stats = CombinedStats;
	Stats.Health = Stats.MaxHealth;
}

void AEnemyGenerator::GenerateEnemyMesh()
{
	if (EnemyMeshes.Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, EnemyMeshes.Num() - 1);
		//Tweak here to use the inhereted mesh from base character (Different to old gen)
		GetMesh()->SetSkeletalMesh(EnemyMeshes[RandomIndex]);
	}
}

FEnemyStats AEnemyGenerator::GetEnemyStats() const
{
	FEnemyStats FinalStats;
	
	//gets the current mesh asset
	USkeletalMesh* CurrentMesh = GetMesh()->GetSkeletalMeshAsset();
	
	//checks that is is valid and the stat map contains it 
	if (CurrentMesh && EnemyMeshStatMap.Contains(CurrentMesh))
	{
		//returns the current meshes stats
		FinalStats = FinalStats + EnemyMeshStatMap[CurrentMesh];
	}
	
	//Looks a lot cleaner than its predecessor
	
	// randomly assign a class and then tweak some variables based on what class they are
	int32 RandomClass = FMath::RandRange(0, static_cast<int32>(EEnemyClass::MAX) - 1);
	FinalStats.ClassType = static_cast<EEnemyClass>(RandomClass);

	switch (FinalStats.ClassType)
	{
	case EEnemyClass::Swordsman:
		ClassHatComponent->SetStaticMesh(SwordsmanHelm);
		EnemyWeaponComponent->SetStaticMesh(SwordsmanWeapon);
		FinalStats.ClassBT = SwordsmanBT;
		break;
	case EEnemyClass::Mage:
		ClassHatComponent->SetStaticMesh(MageHelm);
		EnemyWeaponComponent->SetStaticMesh(MageWeapon);
		FinalStats.ClassBT = MageBT;
		break;
	default:
		break;
	}

	//fallback if mesh isnt valid
	return FinalStats;
}

void AEnemyGenerator::OnEnemyShoot(float DamageToDeal)
{
	EnemyShot.Broadcast(DamageToDeal);
}


