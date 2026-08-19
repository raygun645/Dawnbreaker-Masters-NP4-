// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_Wander.generated.h"

/**
 * 
 */
UCLASS()
class DUNGEONCRAWLER_API UBTTask_Wander : public UBTTaskNode
{
	GENERATED_BODY()

	public:
	UBTTask_Wander();

	UPROPERTY(EditAnywhere, Category = "Wander")
	FBlackboardKeySelector WanderKey;

	protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	private:
	FVector GetRandomPoint(const FVector& Start, float Radius, UWorld* World);
};
