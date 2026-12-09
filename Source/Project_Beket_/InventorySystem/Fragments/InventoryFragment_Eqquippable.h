// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryItemFragment.h"
#include "InventoryFragment_Eqquippable.generated.h"

class UItemActions;
class UEquipmentDefinition;
/**
 * 
 */
UCLASS()
class PROJECT_BEKET__API UInventoryFragment_Eqquippable : public UInventoryItemFragment
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	TSubclassOf<UEquipmentDefinition> EquipmentDefinition;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Instanced ,Category = "Actions")
	TArray<TObjectPtr<UItemActions>> Actions;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Instanced ,Category = "Actions")
	TArray<TObjectPtr<UItemActions>> UnActions; 


};
	