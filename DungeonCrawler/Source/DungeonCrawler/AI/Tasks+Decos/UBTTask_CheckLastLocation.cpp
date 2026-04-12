// Fill out your copyright notice in the Description page of Project Settings.


#include "UBTTask_CheckLastLocation.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UUBTTask_CheckLastLocation::UUBTTask_CheckLastLocation()
{
	NodeName = "CheckLastLocation";
}

EBTNodeResult::Type UUBTTask_CheckLastLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	
	FVector LocationToCheck = BlackboardComp->GetValueAsVector("LastSeenLocation");
	
	if (!AICon) return EBTNodeResult::Failed;
	
	AICon->MoveToLocation(LocationToCheck, 50.0f); // move to last seen location
	
	return EBTNodeResult::Succeeded;
	
}
