// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "UBTTask_ClearValue.generated.h"

/**
 * 
 */
UCLASS()
class DUNGEONCRAWLER_API UUBTTask_ClearValue : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UUBTTask_ClearValue();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
