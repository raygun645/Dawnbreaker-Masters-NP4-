// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BTAgent.generated.h"

UCLASS()
class DUNGEONCRAWLER_API ABTAgent : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABTAgent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//detection for overlapping
	void NotifyActorBeginOverlap(AActor* OtherActor) override;
	void NotifyActorEndOverlap(AActor* OtherActor) override;

};
