// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayMontage.generated.h"

/**
 * 
 */
UCLASS()
class DUNGEONCRAWLER_API UBTTask_PlayMontage : public UBTTaskNode
{
	GENERATED_BODY()
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* MontageToPlay;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AAIController* AIController;
	
	UFUNCTION()
	void HandleMontageNotifies(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);
};
