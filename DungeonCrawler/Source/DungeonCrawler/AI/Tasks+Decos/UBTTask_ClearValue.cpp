// Fill out your copyright notice in the Description page of Project Settings.


#include "UBTTask_ClearValue.h"

#include "BehaviorTree/BlackboardComponent.h"

UUBTTask_ClearValue::UUBTTask_ClearValue()
{
	NodeName = "Clear Blackboard Value";
}

EBTNodeResult::Type UUBTTask_ClearValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	
	if (BlackboardComp)
	{
		BlackboardComp->ClearValue(GetSelectedBlackboardKey());
		
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
