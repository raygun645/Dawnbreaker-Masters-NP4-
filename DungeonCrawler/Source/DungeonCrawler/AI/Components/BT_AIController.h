// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AISenseConfig_Prediction.h"
#include "BT_AIController.generated.h"

/**
 * 
 */
UCLASS()
class DUNGEONCRAWLER_API ABT_AIController : public AAIController
{
	GENERATED_BODY()
public:
	ABT_AIController();

	virtual FGenericTeamId GetGenericTeamId() const override
	;
	
protected:
	UPROPERTY(EditAnywhere,BlueprintReadOnly ,Category = "BT Controller")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	virtual void OnPossess(APawn* InPawn) override;

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAIPerceptionComponent* AIPerceptionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAISenseConfig_Sight* SightConfig;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAISenseConfig_Prediction* PredictionConfig;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	FGenericTeamId TeamId;
};
