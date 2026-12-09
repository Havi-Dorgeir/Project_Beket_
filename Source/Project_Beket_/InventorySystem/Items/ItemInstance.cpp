// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemInstance.h"
#include "ItemDefinition.h"
#include "Project_Beket_/InventorySystem/Fragments/InventoryItemFragment.h"

float UItemInstance::GetStatsValue(FGameplayTag StatTag)
{
	return  StatsMap.FindRef(StatTag);
}

void UItemInstance::SetStatsValue(FGameplayTag StatTag, float Value)
{
	StatsMap.Add(StatTag, Value);
}



void UItemInstance::Initialize(TSubclassOf<UItemDefinition> ItemDef, const TMap<FGameplayTag,float>& InitStats)
{
	if (!ItemDef)
	{
		return;
	}
	ItemDefinition = ItemDef;
	UItemDefinition* ItemCDO = ItemDefinition.GetDefaultObject();
	for (const TObjectPtr<UInventoryItemFragment> & Fragment: ItemCDO->ItemFragments)
	{
		Fragment->OnIstanceCreated(this);
			
	}	
	if (!InitStats.IsEmpty())
	{
		StatsMap = InitStats;
	}
}

const UInventoryItemFragment* UItemInstance::FindFragmentByClass(
	const TSubclassOf<UInventoryItemFragment> FragmentClass)
{
	if (!FragmentClass) return nullptr;
	UItemDefinition* ItemCDO = ItemDefinition.GetDefaultObject();
	return ItemCDO->FindFragmentByClass(ItemDefinition,FragmentClass);
}

FText UItemInstance::GetStatDisplayName(FGameplayTag StatTag)
{
	if (!StatTag.IsValid())
	{
		return FText::GetEmpty();
	}

	// 1. Словарь соответствий тегов и локализованных названий
	static const TMap<FName, FText> StatDisplayNames = {
		{ FName("Item.Stat.UsesLeft"), NSLOCTEXT("ItemStats", "UsesLeft", "Uses Left") },
		{ FName("Item.Stat.Durability"),   NSLOCTEXT("ItemStats","Durability","Durability") },
		// { FName("Item.Stat.Defense"),  NSLOCTEXT("ItemStats", "Defense",  "Защита") },
	};

	const FName TagName = StatTag.GetTagName();

	if (const FText* FoundName = StatDisplayNames.Find(TagName))
	{
		return *FoundName;
	}

	// 2. Fallback: автоматическое красивое форматирование для новых тегов
	FString TagString = TagName.ToString();
	int32 LastDotIndex = INDEX_NONE;
	if (TagString.FindLastChar('.', LastDotIndex))
	{
		TagString = TagString.RightChop(LastDotIndex + 1);
	}

	FString PrettyString;
	for (int32 i = 0; i < TagString.Len(); ++i)
	{
		const TCHAR Char = TagString[i];
		if (i > 0 && FChar::IsUpper(Char) && !FChar::IsUpper(TagString[i - 1]))
		{
			PrettyString.AppendChar(' ');
		}
		PrettyString.AppendChar(Char);
	}

	return FText::FromString(PrettyString);
}

 