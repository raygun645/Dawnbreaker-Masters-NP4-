// Fill out your copyright notice in the Description page of Project Settings.


#include "BTDecorator_IsInAttackRange.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_IsInAttackRange::UBTDecorator_IsInAttackRange()
{
	NodeName = TEXT("Is In Attack Range");
}

bool UBTDecorator_IsInAttackRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory) const
{
	//gets AI and blackboard
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();

	if (AIController && BlackboardComponent) //checks they're valid
	{
		//gets the AI pawn and the target
		AActor* AIPawn = AIController->GetPawn();
		AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

		if (AIPawn && TargetActor) //checks they're valid
		{
			//returns the distance 
			const float Distance = FVector::Dist(AIPawn->GetActorLocation(), TargetActor->GetActorLocation());
			return Distance <= AttackRange;
		}
	}

	return false;
}
