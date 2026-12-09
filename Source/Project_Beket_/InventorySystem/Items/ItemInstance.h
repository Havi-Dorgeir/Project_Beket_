// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ItemDefinition.h"
#include "UObject/Object.h"
#include "ItemInstance.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECT_BEKET__API UItemInstance : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<UItemDefinition> ItemDefinition;
	
	UPROPERTY(BlueprintReadOnly)
	TMap<FGameplayTag,float> StatsMap;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item Stats", meta = (Categories = "Item.Stat"))
	float GetStatsValue(FGameplayTag StatTag);
	
	UFUNCTION(BlueprintCallable, Category = "Item Stats", meta = (Categories = "Item.Stat"))
	void SetStatsValue(FGameplayTag StatTag, float Value);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item Stats", meta = (Categories = "Item.Stat"))
	static FText GetStatDisplayName(FGameplayTag StatTag);
	
	UFUNCTION(BlueprintCallable, Category = "Item Instance", meta = (AutoCreateRefTerm = "InitStats"))
	void Initialize(TSubclassOf<UItemDefinition> ItemDef,const TMap<FGameplayTag,float>& InitStats);
	
	UFUNCTION(BlueprintCallable,BlueprintPure, meta=(DeterminesOutputType = "FragmentClass"))
	 const UInventoryItemFragment* FindFragmentByClass(const TSubclassOf<UInventoryItemFragment> FragmentClass);
};
