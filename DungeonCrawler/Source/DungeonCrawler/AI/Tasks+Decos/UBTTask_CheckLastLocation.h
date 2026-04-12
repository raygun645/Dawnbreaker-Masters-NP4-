// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "UBTTask_CheckLastLocation.generated.h"

/**
 * 
 */
UCLASS()
class DUNGEONCRAWLER_API UUBTTask_CheckLastLocation : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UUBTTask_CheckLastLocation();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
