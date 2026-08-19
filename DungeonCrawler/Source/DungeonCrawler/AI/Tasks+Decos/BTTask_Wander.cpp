// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Wander.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_Wander::UBTTask_Wander()
{
	NodeName = "GetWanderLocation";
}

EBTNodeResult::Type UBTTask_Wander::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//Get the controller and the pawn, if not fail
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* AIPawn = AICon ? AICon->GetPawn() : nullptr;
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();

	if (!AICon || !AIPawn) return EBTNodeResult::Failed;

	//Start point and a random point to move to
	FVector Origin = AIPawn->GetActorLocation();
	FVector RandomPoint = GetRandomPoint(Origin, 800.f, AIPawn->GetWorld());
	
	BlackboardComp->SetValueAsVector(WanderKey.SelectedKeyName, RandomPoint);

	//AICon->MoveToLocation(RandomPoint, 50.f);

	return EBTNodeResult::Succeeded;
}

FVector UBTTask_Wander::GetRandomPoint(const FVector& Start, float Radius, UWorld* World)
{
	//Gets a random reachable point and returns its location
	FNavLocation Result;
	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(World);
	if (NavSys && NavSys->GetRandomReachablePointInRadius(Start, Radius, Result))
	{
		return Result.Location;
	}
	return Start;
}
