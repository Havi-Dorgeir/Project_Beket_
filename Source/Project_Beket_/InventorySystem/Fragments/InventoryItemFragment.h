// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Project_Beket_/InventorySystem/Items/ItemInstance.h"
#include "UObject/Object.h"
#include "InventoryItemFragment.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, Abstract, DefaultToInstanced, EditInlineNew)
class PROJECT_BEKET__API UInventoryItemFragment : public UObject
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintNativeEvent)
	void OnIstanceCreated(UItemInstance* ItemInstance);
};

inline void  UInventoryItemFragment::OnIstanceCreated_Implementation(UItemInstance* ItemInstance)
{

}