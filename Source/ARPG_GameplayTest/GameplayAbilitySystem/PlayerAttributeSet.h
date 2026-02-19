// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "PlayerAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS_BASIC(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class ARPG_GAMEPLAYTEST_API UPlayerAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:

	UPlayerAttributeSet();
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UPlayerAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_HealthMax)
	FGameplayAttributeData HealthMax;
	ATTRIBUTE_ACCESSORS_BASIC(UPlayerAttributeSet, HealthMax)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS_BASIC(UPlayerAttributeSet, Mana)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_ManaMax)
	FGameplayAttributeData ManaMax;
	ATTRIBUTE_ACCESSORS_BASIC(UPlayerAttributeSet, ManaMax)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_AttackSpeed)
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS_BASIC(UPlayerAttributeSet, AttackSpeed)
public:

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void OnRep_Health(FGameplayAttributeData& PreviousValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, Health, PreviousValue);
	}

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void OnRep_HealthMax(FGameplayAttributeData& PreviousValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, HealthMax, PreviousValue);
	}

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void OnRep_Mana(FGameplayAttributeData& PreviousValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, Mana, PreviousValue);
	}

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void OnRep_ManaMax(FGameplayAttributeData& PreviousValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, ManaMax, PreviousValue);
	}

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void OnRep_AttackSpeed(FGameplayAttributeData& PreviousValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, AttackSpeed, PreviousValue);
	}

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	
	
};
