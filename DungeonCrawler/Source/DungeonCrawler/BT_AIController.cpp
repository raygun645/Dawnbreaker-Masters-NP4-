// Fill out your copyright notice in the Description page of Project Settings.


#include "BT_AIController.h"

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
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

		AIPerceptionComp->ConfigureSense(*SightConfig);
		AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
	}

	SetPerceptionComponent(*AIPerceptionComp);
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

	//this will change once integrated into the full game, right now there is only one actor to detect so it isnt an issue 
	if (Stimulus.WasSuccessfullySensed())
	{
		//player seen = Set target
		GetBlackboardComponent()->SetValueAsObject("TargetActor", Actor);
	}
	else
	{
		//lost sight = Clear target
		GetBlackboardComponent()->ClearValue("TargetActor");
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
