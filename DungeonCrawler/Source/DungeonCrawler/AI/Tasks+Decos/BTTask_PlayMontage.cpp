// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_PlayMontage.h"

#include "AIController.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"

EBTNodeResult::Type UBTTask_PlayMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;
		
	AEnemyGenerator* ControlledEnemy = Cast<AEnemyGenerator>(AIController->GetPawn()); 
	if (!ControlledEnemy) return EBTNodeResult::Failed;
	
	if (UAnimInstance* AnimInstance = ControlledEnemy->GetMesh()->GetAnimInstance())
	{
		// remove prevents stacking of bindings, in this case stops shots stacking
		AnimInstance->OnPlayMontageNotifyBegin.RemoveDynamic(this, &UBTTask_PlayMontage::HandleMontageNotifies);
		AnimInstance->OnPlayMontageNotifyBegin.AddDynamic(this, &UBTTask_PlayMontage::HandleMontageNotifies);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("binding issue"));
		return EBTNodeResult::Failed;
	}
	
	ControlledEnemy->PlayAnimMontage(MontageToPlay);
	
	return EBTNodeResult::Succeeded;
}

void UBTTask_PlayMontage::HandleMontageNotifies(FName NotifyName,
	const FBranchingPointNotifyPayload& BranchingPointPayload)
{
	if (NotifyName == "Shoot")
	{
		AEnemyGenerator* ControlledEnemy = Cast<AEnemyGenerator>(AIController->GetPawn()); 
		if (ControlledEnemy)
		{
			UE_LOG(LogTemp, Warning, TEXT("MAGIC SHOT"));
			float Damage = ControlledEnemy->Stats.Damage;
			ControlledEnemy->EnemyShot.Broadcast(-Damage);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("issue in notify"));
		}
	}
}
