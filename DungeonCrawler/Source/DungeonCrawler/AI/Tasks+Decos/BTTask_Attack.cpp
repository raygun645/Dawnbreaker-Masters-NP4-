// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Attack.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "DungeonCrawler/AI/Components/EnemySwordTrace.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"
#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = TEXT("Attack");
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	MyOwnerComp = &OwnerComp;
	AIController = OwnerComp.GetAIOwner();

	if (!AIController || !AIController->GetPawn())
	{
		return EBTNodeResult::Failed;
	}

	APawn* AIPawn = AIController->GetPawn();
	UBlackboardComponent* Blackboard = AIController->GetBlackboardComponent();
	

	AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject("TargetActor")); //key name
	if (!TargetActor)
	{
		return EBTNodeResult::Failed;
	}
	AEnemyGenerator* Enemy = Cast<AEnemyGenerator>(AIPawn);

	if (Enemy && Enemy->IsDead == false && Enemy->GetClass()->ImplementsInterface(UEnemySwordTrace::StaticClass()))
	{
		// this now passes to the enemy, which then passes to the animation logic
		Enemy->SwordTrace();
		UE_LOG(LogTemp, Warning, TEXT("Enemy Attacked"));

		// //OLD ATTACK TRACE LOGIC
		// //sphere trace for attack
		// FHitResult HitResults;
		// const FVector Start = AIPawn->GetActorLocation() + FVector(0, 0, 100.f); //raised to stop it colliding with ground
		// const FVector End = TargetActor->GetActorLocation();
		// float Radius = 50.f;
		// TArray<AActor*> ActorsToIgnore;
		// ActorsToIgnore.Add(AIPawn);
		//
		// bool AttackTrace = UKismetSystemLibrary::SphereTraceSingle(
		// 	GetWorld(),
		// 	Start,
		// 	End,
		// 	Radius,
		// 	UEngineTypes::ConvertToTraceType(ECC_Visibility),
		// 	false,
		// 	ActorsToIgnore,
		// 	EDrawDebugTrace::ForDuration,
		// 	HitResults,
		// 	true
		// 	);
		//
		// if (AttackTrace)
		// {
		// 	ADungeonCrawlerCharacter* HitPlayer = Cast<ADungeonCrawlerCharacter>(HitResults.GetActor());
		//
		// 	if (HitPlayer)
		// 	{
		// 		float DamageToDeal = Enemy->Stats.Damage;
		// 		HitPlayer->ApplyPlayerHealthChange(-DamageToDeal); // - for damage
		// 		UE_LOG(LogTemp, Warning, TEXT("Enemy Attacking for %f"), DamageToDeal);
		// 	}
		//
		// }
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WA WA WE WO ENEMY DEAD"));
	}
	
	
	
	UWorld* World = AIController->GetPawn()->GetWorld();
	if (World)
	{
		World->GetTimerManager().SetTimer(
			AttackTimerHandle,
			this,
			&UBTTask_Attack::OnAttackTimerFinished,
			AttackDuration,
			false
			);

		return EBTNodeResult::InProgress;
	}

	return EBTNodeResult::Failed;

}

void UBTTask_Attack::OnAttackTimerFinished()
{
	if (AIController && AIController->GetPawn())
	{
		UWorld* World = AIController->GetPawn()->GetWorld();
		if (World)
		{
			World->GetTimerManager().ClearTimer(AttackTimerHandle);
		}
	}

	if (MyOwnerComp)
	{
		FinishLatentTask(*MyOwnerComp, EBTNodeResult::Succeeded);
	}
}
