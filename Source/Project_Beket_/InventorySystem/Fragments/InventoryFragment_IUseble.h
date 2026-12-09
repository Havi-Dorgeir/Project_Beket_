// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryItemFragment.h"
#include "InventoryFragment_IUseble.generated.h"

class UItemActions;
/**
 * В
 */
UCLASS()
class PROJECT_BEKET__API UInventoryFragment_IUseble : public UInventoryItemFragment
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	bool Use(AActor* ItemOwner, UItemInstance* ItemInstance);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	bool bConsumeOnUse = true;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Instanced ,Category = "Actions")
	TArray<TObjectPtr<UItemActions>> OnUseActions;
};
