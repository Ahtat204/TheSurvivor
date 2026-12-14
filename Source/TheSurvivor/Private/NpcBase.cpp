// Fill out your copyright notice in the Description page of Project Settings.


#include "NpcBase.h"


#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include"Perception/AISense_Sight.h"
#include"Perception/AISense_Hearing.h"

ANpcBase::ANpcBase(const FObjectInitializer& ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	SetupStimuliSource();
}

// Called when the game starts or when spawned
void ANpcBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ANpcBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(Perception))
	{
		Perception->UnregisterFromPerceptionSystem();	}
	Super::EndPlay(EndPlayReason);
}

void ANpcBase::SetupStimuliSource()
{
	Perception=CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Perception"));
	if (IsValid(Perception))
	{
		Perception->RegisterForSense(TSubclassOf<UAISense_Sight>());
		Perception->RegisterForSense(TSubclassOf<UAISense_Hearing>());
		Perception->RegisterWithPerceptionSystem();

	}
}

// Called to bind functionality to input
void ANpcBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

