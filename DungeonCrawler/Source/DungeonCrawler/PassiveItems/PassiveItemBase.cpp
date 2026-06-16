// Fill out your copyright notice in the Description page of Project Settings.


#include "PassiveItemBase.h"

void APassiveItemBase::OnPassiveCollection()
{
	// hide item
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorTickEnabled(false);
}
