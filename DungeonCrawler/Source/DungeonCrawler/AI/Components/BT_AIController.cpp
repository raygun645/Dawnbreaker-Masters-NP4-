// Fill out your copyright notice in the Description page of Project Settings.


#include "BT_AIController.h"

#include "DungeonCrawler/DungeonCrawler.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"
#include "Perception/AISense_Prediction.h"

//Perception stuff, never used it in C++ before but it functions
ABT_AIController::ABT_AIController()
{
	//Set up for perception and sight
	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	PredictionConfig = CreateDefaultSubobject<UAISenseConfig_Prediction>(TEXT("PredictionConfig"));
	
	// stats for sight
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 1800.f;
	SightConfig->PeripheralVisionAngleDegrees = 45.f;
	SightConfig->SetMaxAge(5.f);

	//detection params 
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = false;
	
	// stats for prediction
	PredictionConfig->SetMaxAge(2.0f);

	AIPerceptionComp->ConfigureSense(*SightConfig);
	AIPerceptionComp->ConfigureSense(*PredictionConfig);
	AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
	
	

	SetPerceptionComponent(*AIPerceptionComp);

	TeamId = AITeamId;
}

FGenericTeamId ABT_AIController::GetGenericTeamId() const
{
	return TeamId;
}

void ABT_AIController::BeginPlay()
{
	Super::BeginPlay();

	if (AIPerceptionComp)
	{
		AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &ABT_AIController::OnTargetPerceptionUpdated);
	}
}

void ABT_AIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!GetBlackboardComponent()) return;
	
	TSubclassOf<UAISense> UsedSense = UAIPerceptionSystem::GetSenseClassForStimulus(GetWorld(), Stimulus);
	
	if (UsedSense == UAISense_Sight::StaticClass())
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			//player seen = Set target
			GetBlackboardComponent()->SetValueAsObject("TargetActor", Actor);
		}
		else
		{
			//get the actor that is currently set as the target
			AActor* CurrentTarget = Cast<AActor>(GetBlackboardComponent()->GetValueAsObject("TargetActor"));

			// If the actor we just lost is our current target, then clear it
			if (Actor == CurrentTarget)
			{
				GetBlackboardComponent()->ClearValue("TargetActor");
			
				GetBlackboardComponent()->SetValueAsVector("LastSeenLocation", CurrentTarget->GetActorLocation());
			}
		}
	}
	else if (UsedSense == UAISense_Prediction::StaticClass())
	{
		// test for prediction in C++
		GetBlackboardComponent()->SetValueAsVector("PredictedLocation", Stimulus.StimulusLocation);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Something went wrong with the perception component!"));
	}
}

void ABT_AIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	// get the possesed enemy and run its class tree
	AEnemyGenerator* PossesedEnemy = Cast<AEnemyGenerator>(InPawn);
	
	if (PossesedEnemy)
	{
		RunBehaviorTree(PossesedEnemy->Stats.ClassBT);
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Tree running"));
	}
	else
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Cast failed for enemy"));
	}

	// if (ensureMsgf(BehaviorTree, TEXT("No Behviour tree selected")))
	// {
	// 	RunBehaviorTree(BehaviorTree);
	// }
}
