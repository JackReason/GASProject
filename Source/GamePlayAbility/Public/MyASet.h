// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "MyASet.generated.h"

// #define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
// 	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
// 	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
// 	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
// 	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)


UCLASS()
class GAMEPLAYABILITY_API UMyASet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	
	UMyASet();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing= OnRep_Health)
	FGameplayAttributeData Health; 
	ATTRIBUTE_ACCESSORS_BASIC(UMyASet, Health)
	
	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing= OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth; 
	ATTRIBUTE_ACCESSORS_BASIC(UMyASet, MaxHealth)
	
	UPROPERTY(BlueprintReadOnly, Category = "Energy", ReplicatedUsing= OnRep_Energy)
	FGameplayAttributeData Energy; 
	ATTRIBUTE_ACCESSORS_BASIC(UMyASet, Energy)
	
	UPROPERTY(BlueprintReadOnly, Category = "Energy", ReplicatedUsing= OnRep_MaxEnergy)
	FGameplayAttributeData MaxEnergy; 
	ATTRIBUTE_ACCESSORS_BASIC(UMyASet, MaxEnergy)
	
	UPROPERTY(BlueprintReadOnly, Category = "Power", ReplicatedUsing= OnRep_Power)
	FGameplayAttributeData Power; 
	ATTRIBUTE_ACCESSORS_BASIC(UMyASet, Power)
	
protected:
	
	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UMyASet, Health, OldHealth);
	}
	
	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UMyASet, MaxHealth, OldMaxHealth);
	}
	
	UFUNCTION()
	virtual void OnRep_Energy(const FGameplayAttributeData& OldEnergy)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UMyASet, Energy, OldEnergy);
	}
	
	UFUNCTION()
	virtual void OnRep_MaxEnergy(const FGameplayAttributeData& OldMaxEnergy)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UMyASet, MaxEnergy, OldMaxEnergy);
	}
	
	UFUNCTION()
	virtual void OnRep_Power(const FGameplayAttributeData& OldPower)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UMyASet, Power, OldPower);
	}
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
};

