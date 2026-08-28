// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PassiveItemPedestal.generated.h"

class APassiveItemBase;

UCLASS()
class DUNGEONCRAWLER_API APassiveItemPedestal : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APassiveItemPedestal();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* PedestalMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* PassiveItemSpawnPoint;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<APassiveItemBase>> PassiveItemClasses;
};
