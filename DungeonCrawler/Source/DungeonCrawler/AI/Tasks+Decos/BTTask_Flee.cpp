// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Flee.h"

#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_Flee::UBTTask_Flee()
{
	NodeName = "Flee";
}

EBTNodeResult::Type UBTTask_Flee::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//Getting the controller, Blackboard and target, if not valid, fail
	AAIController* AICon = OwnerComp.GetAIOwner();
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject("TargetActor"));
	APawn* SelfPawn = AICon ? AICon->GetPawn() : nullptr;

	if (!AICon || !Target || !SelfPawn) return EBTNodeResult::Failed;

	//Flee from the actor
	FVector FleeFrom = Target->GetActorLocation();
	FVector FleeTo = GetFleeLocation(SelfPawn->GetActorLocation(), FleeFrom, 800.f);

	AICon->MoveToLocation(FleeTo, 50.f);
	return EBTNodeResult::Succeeded;
}

FVector UBTTask_Flee::GetFleeLocation(const FVector& From, const FVector& To, float Distance)
{
	//Gets a direction then goal using the direction
	FVector Direction = (From - To).GetSafeNormal();
	FVector Goal = From + Direction * Distance;

	//Points to the goal for navigation
	FNavLocation Result;
	if (UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld()))
	{
		if (NavSys->ProjectPointToNavigation(Goal, Result, FVector(200.f)))
		{
			return Result.Location;
		}
	}

	return From;
}
