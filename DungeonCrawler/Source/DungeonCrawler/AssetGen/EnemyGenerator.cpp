// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyGenerator.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "DungeonCrawler/DungeonCrawlerGameState.h"

// Sets default values
AEnemyGenerator::AEnemyGenerator()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//generic root
	//RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	EnemyMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EnemyMesh"));
	//EnemyMeshComponent->SetupAttachment(RootComponent);

	IsDead = false;
}

void AEnemyGenerator::Tick(float DeltaTime)
{
	//i dont like it but need to because using ACharacter base doesnt work for this
	Super::Tick(DeltaTime);

	//get the pawn's velocity
	const FVector Velocity = GetVelocity();

	//only rotate if the pawn is moving
	if (!Velocity.IsNearlyZero())
	{
		//find the rotation that points in the direction of velocity
		const FRotator TargetRotation = Velocity.Rotation();

		//interpolate from the current rotation to the target rotation
		FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, TurnSpeed);

		//apply the new rotation to the actor
		SetActorRotation(NewRotation);
	}
}

void AEnemyGenerator::ApplyEnemyHealthChange(float Value)
{
	//same as the player function (-Value = dmg / +value = heal)
	Stats.Health += Value;
	Stats.Health = FMath::Clamp(Stats.Health, 0, Stats.MaxHealth);

	HealthChanged.Broadcast(Stats.Health, Stats.MaxHealth);

	if (Stats.Health <= 0)
	{
		
		UE_LOG(LogTemp, Warning, TEXT("EnemyDead!!!"));
		EnemyDeath.Broadcast();//For the UI

		IsDead = true;
		ADungeonCrawlerGameState* GameState = GetWorld()->GetGameState<ADungeonCrawlerGameState>();
		if (GameState)
		{
			GameState->OnEnemyKilled.Broadcast(); //For the player
		}
	}
}

// Called when the game starts or when spawned
void AEnemyGenerator::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEnemyGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	GenerateEnemyMesh();
	FEnimStats combinedStats = GetEnemyStats();
	Stats = combinedStats;
	Stats.Health = Stats.MaxHealth;
}

void AEnemyGenerator::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (OtherActor->ActorHasTag("Player"))
	{
		if (AAIController* AICon = Cast<AAIController>(GetController()))
		{
			if (UBlackboardComponent* BB = AICon->GetBlackboardComponent())
			{
				BB->SetValueAsBool("ShouldFlee?", true);
			}
		}
	}
}

void AEnemyGenerator::NotifyActorEndOverlap(AActor* OtherActor)
{
	Super::NotifyActorEndOverlap(OtherActor);

	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBlackboardComponent* BB = AICon->GetBlackboardComponent())
		{
			BB->SetValueAsBool("ShouldFlee?", false);
		}
	}
}

void AEnemyGenerator::GenerateEnemyMesh()
{
	//same thing we did with gun parts, however this time its with a full mesh
	if (EnemyMeshes.Num() > 0)
	{
		//creates random index and sets the skeletal mesh randomly 
		int32 RandomIndex = FMath::RandRange(0, EnemyMeshes.Num() - 1);
		EnemyMeshComponent->SetSkeletalMesh(EnemyMeshes[RandomIndex]);
	}
}

FEnimStats AEnemyGenerator::GetEnemyStats() const
{
	FEnimStats FinalStats;

	if (EnemyMeshComponent && EnemyMeshComponent->SkeletalMesh && EnemyStatsMap.Contains(EnemyMeshComponent->SkeletalMesh))
	{
		FinalStats = FinalStats + EnemyStatsMap[EnemyMeshComponent->SkeletalMesh];		
	}
	
	return FinalStats;
}


