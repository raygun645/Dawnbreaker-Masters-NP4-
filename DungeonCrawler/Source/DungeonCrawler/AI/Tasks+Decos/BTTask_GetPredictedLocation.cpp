// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_GetPredictedLocation.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "DungeonCrawler/PlayerCharacter/DungeonCrawlerCharacter.h"
#include "Perception/AISense_Prediction.h"

EBTNodeResult::Type UBTTask_GetPredictedLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	
	if (!AIController || !Blackboard) return EBTNodeResult::Failed;
	
	ADungeonCrawlerCharacter* Player = Cast<ADungeonCrawlerCharacter>(Blackboard->GetValueAsObject(ObjectToPredict.SelectedKeyName));
	
	if (!Player) return EBTNodeResult::Failed;
	
	UAISense_Prediction::RequestControllerPredictionEvent(AIController, Player, PredictionTime);
	
	return EBTNodeResult::Succeeded;
}
