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
	
	// seeing if this it better for attacks rather than waiting, also prevents stacking of delegate calls
	Enemy->EnemyEndAttack.RemoveDynamic(this, &UBTTask_Attack::AttackEnder);
	Enemy->EnemyEndAttack.AddDynamic(this, &UBTTask_Attack::AttackEnder);

	if (Enemy && Enemy->IsDead == false && Enemy->Implements<UEnemySwordTrace>())
	{
		// this now passes to the enemy, which then passes to the animation logic
		IEnemySwordTrace::Execute_SwordTrace(Enemy);
		UE_LOG(LogTemp, Warning, TEXT("Enemy Attacked"));
		return EBTNodeResult::InProgress;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WA WA WE WO ENEMY DEAD"));
		return EBTNodeResult::Failed;
	}

}

void UBTTask_Attack::AttackEnder()
{
	FinishLatentTask(*MyOwnerComp, EBTNodeResult::Succeeded);
}