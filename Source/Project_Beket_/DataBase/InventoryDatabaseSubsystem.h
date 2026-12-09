// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SQLiteDatabase.h"
#include "InventoryDatabaseTypes.h"
#include "InventoryDatabaseSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_BEKET__API UInventoryDatabaseSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	private:
	FSQLiteDatabase Database;	
	public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory Database")
	bool SaveInventoryToSlot(const FString& SlotName, FVector PlayerLocation, float PlayerYaw, const TArray<FSavedInventoryItemData>& SavedItems );
	UFUNCTION(BlueprintCallable, Category = "Inventory Database")
	bool LoadInventoryFromSlot(const FString& SlotName, FVector& OutPlayerLocation, float& OutPlayerYaw, TArray<FSavedInventoryItemData>& OutSavedItems );
	UFUNCTION(BlueprintCallable, Category = "Inventory Database")
	TArray<FSaveSlotSummary> GetAllSaveSlots();
	UFUNCTION(BlueprintCallable, Category = "Inventory Database")
	TArray<FRarityAnalyticsRow> GetSlotRarityAnalytics(const  FString& SlotName);
	UFUNCTION(BlueprintCallable, Category = "Inventory Database")
	bool DeleteSaveSlot(const FString& SlotName);
	
};
