// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryFragment_IUseble.h"

#include "Project_Beket_/InventorySystem/ItemActions/ItemActions.h"

bool UInventoryFragment_IUseble::Use(AActor* Actor,UItemInstance* ItemInstance)
{
	
	bool dAnySucceeded = false;
	
	for ( const TObjectPtr<UItemActions>& Action : OnUseActions)
	{
		if (Action && Action->Execute(Actor, ItemInstance))
		{
			dAnySucceeded = true;
		}
	}
	return dAnySucceeded;
}
