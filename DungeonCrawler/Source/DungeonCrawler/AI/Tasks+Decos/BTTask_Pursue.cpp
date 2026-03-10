// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Pursue.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_Pursue::UBTTask_Pursue()
{
	NodeName = "Pursue";
}

EBTNodeResult::Type UBTTask_Pursue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//Getting controller, Blackboard and target actor, with the actor being set as the blackboard key
	AAIController* AICon = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();

	AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject("TargetActor"));

	//Not valid?, Fail
	if (!AICon || !TargetActor) return EBTNodeResult::Failed;

	AICon->MoveToActor(TargetActor, AcceptanceRadius);

	return EBTNodeResult::Succeeded;
}
