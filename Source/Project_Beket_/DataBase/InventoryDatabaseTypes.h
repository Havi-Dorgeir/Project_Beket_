// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Project_Beket_/InventorySystem/Items/ItemDefinition.h"
#include "InventoryDatabaseTypes.generated.h"
USTRUCT(BlueprintType)

struct FSavedInventoryItemData 
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	TSubclassOf<UItemDefinition> ItemDefClass;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 SlotIndex = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 Quantity = 1;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 HotbarIndex = -1;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	TMap<FGameplayTag, float> StatsMap;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	FGameplayTag EquippedSlotTag;
};
USTRUCT(BlueprintType)
struct FSaveSlotSummary 
{
	
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 SlotId = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	FString SlotName;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	FString UpdatedAt;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 ItemCount = 0;
};
USTRUCT(BlueprintType)
struct  FRarityAnalyticsRow
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	FString Rarity;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 StackCount = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Inventory Database")
	int32 TotalQuantity = 0;
	
};

