// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Project_Beket_/InventorySystem/Items/ItemInstance.h"
#include "UObject/Object.h"
#include "ItemActions.generated.h"

/**ы
 * 
 */
UCLASS(Blueprintable,BlueprintType, Abstract, DefaultToInstanced, EditInlineNew)
class PROJECT_BEKET__API UItemActions : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintImplementableEvent)
	bool Execute(AActor* ItemOwner, UItemInstance* ItemInstance);
};
