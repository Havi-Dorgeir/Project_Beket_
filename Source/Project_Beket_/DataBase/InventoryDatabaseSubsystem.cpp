// Fill out your copyright notice in the Description page of Project Settings.
#include "InventoryDatabaseSubsystem.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "SQLitePreparedStatement.h"

void UInventoryDatabaseSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	const FString DbDir=FPaths::ProjectSavedDir()/ TEXT("InventoryDatabase");
	IFileManager::Get().MakeDirectory(*DbDir , true);
	const FString DbPath = DbDir / TEXT("InventoryDatabase.db");
	if (!Database.Open(*DbPath, ESQLiteDatabaseOpenMode::ReadWriteCreate))
	{
		UE_LOG(LogTemp,Error, TEXT("Inventory database schema loading error: %s"),*Database.GetLastError());
		return;
	}
	
	Database.Execute(TEXT("PRAGMA foreign_keys = ON;"));
	Database.Execute(TEXT("PRAGMA journal_mode = WAL;"));
	
	 FString SchemaSql;
	FString SchemaPath =  FPaths::ProjectDir() / TEXT("Database/schema.sql");
		
	if (!FFileHelper::LoadFileToString(SchemaSql,*SchemaPath))
	{
		UE_LOG(LogTemp,Error, TEXT("Inventory database schema loading error: %s"),*SchemaPath);
		return;
	}
	
	TArray<FString> Lines ;
	
	SchemaSql.ParseIntoArrayLines(Lines);
	FString CurrentLine = "";
	bool bInsideTrigger = false;
	for (int i = 0; i < Lines.Num(); ++i)
	{
		FString Trimmed = Lines[i].TrimStartAndEnd();
		if (Trimmed.IsEmpty() || Trimmed.StartsWith(TEXT("--")))
		{
			continue;
		}
		CurrentLine.Append(Lines[i] + TEXT("\n"));
		if (Trimmed.StartsWith(TEXT("CREATE TRIGGER")))
		{
			bInsideTrigger = true;
		}
		else if (Trimmed.StartsWith(TEXT("END")) && bInsideTrigger)
		{
			bInsideTrigger = false;
		}
		 if (!bInsideTrigger && Trimmed.EndsWith(TEXT(";")) ) 
		{
			if(!Database.Execute(*CurrentLine))
			{
				UE_LOG(LogTemp,Error, TEXT("Inventory database schema loading error: %s"),*Database.GetLastError());
				// 	return;
			}
			CurrentLine = "";
			
		}
	}
	
	return;

	
}

void UInventoryDatabaseSubsystem::Deinitialize()
{
	
	if (Database.IsValid())
	{
		Database.Close();
	}
	Super::Deinitialize();
}

bool UInventoryDatabaseSubsystem::SaveInventoryToSlot(const FString& SlotName, FVector PlayerLocation, float PlayerYaw,
                                                      const TArray<FSavedInventoryItemData>& SavedItems)
{
	if (!Database.IsValid() || SlotName.IsEmpty())
	{
		return false;
	}
	bool bCommited = false;
	if (!Database.Execute(TEXT("BEGIN TRANSACTION;")))
	{
		return false;
	}
	ON_SCOPE_EXIT
	{
		if (!bCommited)
		{
			Database.Execute(TEXT("ROLLBACK;"));
		}
		
	 	
	};
	FSQLitePreparedStatement Stmt = Database.PrepareStatement(TEXT("INSERT INTO save_slots (slot_name, updated_at, player_x, player_y, player_z, player_yaw)"
					   " VALUES (@SlotName, datetime('now'), "
		"@X, @Y, @Z, @Yaw) ON CONFLICT(slot_name) "
  "DO UPDATE SET updated_at = datetime('now'), "
  "player_x = excluded.player_x, "
  "player_y = excluded.player_y,"
  "player_z = excluded.player_z,"
  "player_yaw = excluded.player_yaw") );
	int64 SaveId= 0;
	
	double player_x= PlayerLocation.X;
	double player_y = PlayerLocation.Y;
	double player_z = PlayerLocation.Z;
	double player_yaw = double(PlayerYaw);
	if(!Stmt.SetBindingValueByName(TEXT("@X"), player_x) 
		|| !Stmt.SetBindingValueByName(TEXT("@Y"), player_y) 
		|| !Stmt.SetBindingValueByName(TEXT("@Z"), player_z) 
		|| !Stmt.SetBindingValueByName(TEXT("@Yaw"), player_yaw)
		|| !Stmt.SetBindingValueByName(TEXT("@SlotName"), SlotName)
		
		)
		return false;
	if (!Stmt.Execute())
	{
		return false;
	}
	Stmt=Database.PrepareStatement(TEXT("SELECT id FROM save_slots WHERE slot_name = @SlotName"));
	if (!Stmt.IsValid())
	{
		return false;
	}
	if (!Stmt.SetBindingValueByName(TEXT("@SlotName"), SlotName))
	{
		return false;
	}
	if(Stmt.Step() != ESQLitePreparedStatementStepResult::Row)
	{
		UE_LOG(LogTemp,Error, TEXT("Stmt.Step() get error: %s"),*Database.GetLastError());
		return	false;
	}
	Stmt.GetColumnValueByName(TEXT("id"),SaveId);
	
	
	Stmt = Database.PrepareStatement(TEXT("DELETE FROM inventory_instances WHERE save_id = @SaveId;") );
	if(!Stmt.SetBindingValueByName(TEXT("@SaveId"), SaveId))
	{
		return false;
	}
	if (!Stmt.Execute())
	{
		return false;
	}
	for ( const FSavedInventoryItemData& SavedItem : SavedItems )
	{
		
		if (!SavedItem.ItemDefClass)
		{
			
			return false;
		}
		
		
		FString ClassPath = SavedItem.ItemDefClass->GetPathName();
		 FSQLitePreparedStatement FindItemStmt = Database.PrepareStatement(TEXT("SELECT id FROM items WHERE class_path = @ClassPath;") );
		if(!FindItemStmt.IsValid() ||!FindItemStmt.SetBindingValueByName(TEXT("@ClassPath"), ClassPath))
		{
			return false;
		}
		if (FindItemStmt.Step()!=ESQLitePreparedStatementStepResult::Row)
		{
			UE_LOG(LogTemp, Error, TEXT("Item class_path not found in DB: %s"), *ClassPath);
			return false;
		}
		
	
		
		int64 ItemId=0;
		FindItemStmt.GetColumnValueByName(TEXT("id"),ItemId);
		FSQLitePreparedStatement InsertInstStmt  = Database.PrepareStatement(TEXT("INSERT INTO inventory_instances"
										" (save_id, item_id, slot_index, quantity, hotbar_index)"
										" VALUES (@SaveId, @ItemId, @SlotIndex, @Quantity, @HotbarIndex);"));
		if (!InsertInstStmt.SetBindingValueByName(TEXT("@SaveId"), SaveId) 
			|| !InsertInstStmt.SetBindingValueByName(TEXT("@ItemId"), ItemId)
			|| !InsertInstStmt.SetBindingValueByName(TEXT("@SlotIndex"),SavedItem.SlotIndex)
		    || !InsertInstStmt.SetBindingValueByName(TEXT("@Quantity"), SavedItem.Quantity)
		    || !InsertInstStmt.SetBindingValueByName(TEXT("@HotbarIndex"), SavedItem.HotbarIndex))
		{
			return false;
		}
		if (!InsertInstStmt.Execute())
		{
			return false;
		}
		
		 FSQLitePreparedStatement InsertEquipStmt  = Database.PrepareStatement(TEXT("INSERT INTO equipped_items (save_id, equipment_slot_tag, instance_id) VALUES (@SaveId,@EquipmentSlotTag, @InstanceId)"));
		const int64 InstanceId= Database.GetLastInsertRowId();
		if (SavedItem.EquippedSlotTag.IsValid())
		{
			if (!InsertEquipStmt.SetBindingValueByName(TEXT("@SaveId"), SaveId) 
				|| !InsertEquipStmt.SetBindingValueByName(TEXT("@EquipmentSlotTag"),SavedItem.EquippedSlotTag.ToString())
				|| !InsertEquipStmt.SetBindingValueByName(TEXT("@InstanceId"), InstanceId) 
				)
			{
				return false;
			}
			if (!InsertEquipStmt.Execute()) return false;
		}
		for (const TPair<FGameplayTag,float>& Stat : SavedItem.StatsMap)
		{
			if (!Stat.Key.IsValid()) continue;
		FSQLitePreparedStatement InsertStatStmt  = Database.PrepareStatement(
				TEXT("INSERT INTO item_instance_stats"
										 " (instance_id, stat_tag, stat_value) "
										 "VALUES (@InstanceId, @StatTag, @StatValue);"
										 ));
			if (!InsertStatStmt.SetBindingValueByName(TEXT("@InstanceId"), InstanceId) 
				|| !InsertStatStmt.SetBindingValueByName(TEXT("@StatTag"), Stat.Key.ToString())
				|| !InsertStatStmt.SetBindingValueByName(TEXT("@StatValue"), static_cast<double>(Stat.Value))
				)
			{
				return false;
			}
			if(!InsertStatStmt.Execute())
			{
				return false;
			}
		}
		
		
	}
	if (!Database.Execute(TEXT("COMMIT;")))
	{
		return false;
		
	}

  

	
	bCommited = true;
	return true;
}



bool UInventoryDatabaseSubsystem::LoadInventoryFromSlot(const FString& SlotName, FVector& OutPlayerLocation,
                                                        float& OutPlayerYaw, TArray<FSavedInventoryItemData>& OutSavedItems)
{
	OutSavedItems.Empty();
	if (!Database.IsValid() || SlotName.IsEmpty())
	{
		return false;
	}
	FSQLitePreparedStatement SlotStmt =
		Database.PrepareStatement(TEXT
		("SELECT id, player_x, player_y, player_z, player_yaw FROM save_slots WHERE  slot_name = @SlotName;"));
	if (!SlotStmt.SetBindingValueByName(TEXT("@SlotName"),SlotName))
	{
		return false;
	}
	if ( !SlotStmt.IsValid()||SlotStmt.Step()!= ESQLitePreparedStatementStepResult::Row)
	{
		return false;
	}
	int64 SaveId ;
	int64 SlotIndex ;
	int64 instance_id;
	int64 Quantity;
	int64 HotbarIndex;

	FString ClassPath;
	
	SlotStmt.GetColumnValueByName(TEXT("id"),SaveId);
	SlotStmt.GetColumnValueByName(TEXT("player_x"),OutPlayerLocation.X);
	SlotStmt.GetColumnValueByName(TEXT("player_y"),OutPlayerLocation.Y);
	SlotStmt.GetColumnValueByName(TEXT("player_z"),OutPlayerLocation.Z);
	SlotStmt.GetColumnValueByName(TEXT("player_yaw"),OutPlayerYaw);
	FSQLitePreparedStatement ItemsStmt = 
		Database.PrepareStatement
	(TEXT(
		"SELECT inv.id AS instance_id, i.class_path, inv.slot_index, inv.quantity, inv.hotbar_index, eq.equipment_slot_tag "
  "From inventory_instances inv "
  "JOIN items i ON inv.item_id = i.id "
  "LEFT JOIN equipped_items eq ON eq.instance_id = inv.id "
  "WHERE inv.save_id = @SaveId"
  ""));
	if(!ItemsStmt.IsValid()) return false;
	if (!ItemsStmt.SetBindingValueByName(TEXT("@SaveId"),SaveId))
	{
		return false;
	}
	while (ItemsStmt.Step() == ESQLitePreparedStatementStepResult::Row)
	{
		FString EquipTagStr;
		ItemsStmt.GetColumnValueByName(TEXT("instance_id"),instance_id);
		ItemsStmt.GetColumnValueByName(TEXT("class_path"),ClassPath);
		ItemsStmt.GetColumnValueByName(TEXT("slot_index"),SlotIndex);
		ItemsStmt.GetColumnValueByName(TEXT("quantity"),Quantity);
		ItemsStmt.GetColumnValueByName(TEXT("hotbar_index"),HotbarIndex);
		ItemsStmt.GetColumnValueByName(TEXT("equipment_slot_tag"),EquipTagStr);
		UClass* LoadedClass = StaticLoadClass(UItemDefinition::StaticClass(),nullptr,*ClassPath);
		if (LoadedClass == nullptr)
		{
			UE_LOG(LogTemp, Warning,TEXT("LoadedClass is nullptr"));
			continue;
		}
		FSavedInventoryItemData SavedItem;
		SavedItem.ItemDefClass  = LoadedClass;
		SavedItem.SlotIndex    = static_cast<int32>(SlotIndex);
		SavedItem.Quantity    = static_cast<int32>(Quantity);
		SavedItem.HotbarIndex = static_cast<int32>(HotbarIndex);
		if (!EquipTagStr.IsEmpty())
		{
			SavedItem.EquippedSlotTag = FGameplayTag::RequestGameplayTag(FName(*EquipTagStr),false);
		}
		FString StatTag;
		 double	 StatValue;
		 FSQLitePreparedStatement StatsStmt = Database.PrepareStatement(TEXT("SELECT stat_tag, stat_value FROM item_instance_stats WHERE instance_id =@InstanceId;"));
		
		if (!StatsStmt.IsValid()) return false;
		if (!StatsStmt.SetBindingValueByName(TEXT("@InstanceId"),instance_id))
		{
			return false;
		}
		
		while (StatsStmt.Step() == ESQLitePreparedStatementStepResult::Row)
		{
			StatsStmt.GetColumnValueByName(TEXT("stat_tag"),StatTag);
			StatsStmt.GetColumnValueByName(TEXT("stat_value"),StatValue);
			const FGameplayTag StatGameplayTag = FGameplayTag::RequestGameplayTag(FName(*StatTag),false);
			if (StatGameplayTag.IsValid())
			{
				SavedItem.StatsMap.Add(StatGameplayTag,static_cast<float>(StatValue));
			}
		}
		OutSavedItems.Add(SavedItem);	
	}
	
	return true;
}

TArray<FSaveSlotSummary> UInventoryDatabaseSubsystem::GetAllSaveSlots()
{
	TArray<FSaveSlotSummary> Result;
	if (!Database.IsValid())
	{
		return Result;
	}

	FSQLitePreparedStatement Stmt = Database.PrepareStatement(TEXT(
		"SELECT s.id, s.slot_name, s.updated_at, COUNT(inv.id) AS item_count "
		"FROM save_slots s "
		"LEFT JOIN inventory_instances inv ON inv.save_id = s.id "
		"GROUP BY s.id, s.slot_name, s.updated_at "
		"ORDER BY s.updated_at DESC;"));
	if (!Stmt.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("GetAllSaveSlots PrepareStatement failed: %s"), *Database.GetLastError());
		return Result;
	}

	while (Stmt.Step() == ESQLitePreparedStatementStepResult::Row)
	{
		FSaveSlotSummary Summary;
		int64 SlotId = 0;
		int64 ItemCount = 0;
		Stmt.GetColumnValueByName(TEXT("id"), SlotId);
		Stmt.GetColumnValueByName(TEXT("slot_name"), Summary.SlotName);
		Stmt.GetColumnValueByName(TEXT("updated_at"), Summary.UpdatedAt);
		Stmt.GetColumnValueByName(TEXT("item_count"), ItemCount);
		Summary.SlotId = static_cast<int32>(SlotId);
		Summary.ItemCount = static_cast<int32>(ItemCount);
		Result.Add(MoveTemp(Summary));
	}

	return Result;
}

TArray<FRarityAnalyticsRow> UInventoryDatabaseSubsystem::GetSlotRarityAnalytics(const FString& SlotName)
{
	TArray<FRarityAnalyticsRow> Result;
	if (!Database.IsValid() || SlotName.IsEmpty())
	{
		return Result;
	}

	FSQLitePreparedStatement Stmt = Database.PrepareStatement(TEXT(
		"SELECT rarity, stack_count, total_quantity "
		"FROM v_slot_rarity_summary "
		"WHERE slot_name = @SlotName;"));
	if (!Stmt.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("GetSlotRarityAnalytics PrepareStatement failed: %s"), *Database.GetLastError());
		return Result;
	}
	if (!Stmt.SetBindingValueByName(TEXT("@SlotName"), SlotName))
	{
		return Result;
	}

	while (Stmt.Step() == ESQLitePreparedStatementStepResult::Row)
	{
		FRarityAnalyticsRow Row;
		int64 StackCount = 0;
		int64 TotalQuantity = 0;
		Stmt.GetColumnValueByName(TEXT("rarity"), Row.Rarity);
		Stmt.GetColumnValueByName(TEXT("stack_count"), StackCount);
		Stmt.GetColumnValueByName(TEXT("total_quantity"), TotalQuantity);
		Row.StackCount = static_cast<int32>(StackCount);
		Row.TotalQuantity = static_cast<int32>(TotalQuantity);
		Result.Add(MoveTemp(Row));
	}

	return Result;
}

bool UInventoryDatabaseSubsystem::DeleteSaveSlot(const FString& SlotName)
{
	if (!Database.IsValid() || SlotName.IsEmpty())
	{
		return false;
	}
	FSQLitePreparedStatement PreparedStatement = Database.PrepareStatement(TEXT("DELETE FROM  save_slots WHERE slot_name = @SlotName") ); 
	if (!PreparedStatement.IsValid())
	{
		UE_LOG(LogTemp,Error, TEXT("PreparedStatement is not Valid: %s"),*Database.GetLastError());
		return false;
	}
	if (!PreparedStatement.SetBindingValueByName(TEXT("@SlotName"), SlotName))
	{
		return false;
	}
	if(!PreparedStatement.Execute())
	{
		UE_LOG(LogTemp,Error, TEXT("PreparedStatement.Execute() does not work: %s"),*Database.GetLastError());
		return false;
	}
	return  true;
		
	

}
