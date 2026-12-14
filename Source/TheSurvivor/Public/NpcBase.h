// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NpcBase.generated.h"

class UAIPerceptionStimuliSourceComponent;

UCLASS()
class THESURVIVOR_API ANpcBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	explicit ANpcBase(const FObjectInitializer& ObjectInitializer);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Components, meta = (AllowPrivateAccess = "true"))
	UAIPerceptionStimuliSourceComponent* Perception;

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void SetupStimuliSource();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
