// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GamePlayAbility/MyGamePlayAbility.h"
#include "MyGAb.generated.h"

/**
 * 
 */
UCLASS()
class GAMEPLAYABILITY_API UMyGAb : public UGameplayAbility
{
	GENERATED_BODY()
	
public :
	
	UMyGAb();
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Ability")
	EGamePlayAbilityInputID AbilityInputID = EGamePlayAbilityInputID::None;
};
