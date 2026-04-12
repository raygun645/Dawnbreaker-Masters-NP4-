// Fill out your copyright notice in the Description page of Project Settings.


#include "BT_AIController.h"

#include "DungeonCrawler/DungeonCrawler.h"

//Perception stuff, never used it in C++ before but it functions
ABT_AIController::ABT_AIController()
{
	//Set up for perception and sight
	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	if (SightConfig)
	{
		// stats for sight
		SightConfig->SightRadius = 1500.f;
		SightConfig->LoseSightRadius = 1800.f;
		SightConfig->PeripheralVisionAngleDegrees = 90.f;
		SightConfig->SetMaxAge(5.f);

		//detection params 
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = false;

		AIPerceptionComp->ConfigureSense(*SightConfig);
		AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
	}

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

void ABT_AIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (ensureMsgf(BehaviorTree, TEXT("No Behviour tree selected")))
	{
		RunBehaviorTree(BehaviorTree);
	}
}
