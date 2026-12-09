// Fill out your copyright notice in the Description page of Project Settings.


#include "EquipmentInstance.h"

#include "EquipmentDefinition.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Project_Beket_/InventorySystem/Fragments/InventoryFragment_Eqquippable.h"
#include "Project_Beket_/InventorySystem/ItemActions/ItemActions.h"

 static void ReadActions(UItemInstance* ItemInstance, ACharacter* character,bool bIsEquip)
{
 	if (!ItemInstance) return;
 	const UInventoryFragment_Eqquippable* EquippableFragment =
		Cast<UInventoryFragment_Eqquippable>(ItemInstance->FindFragmentByClass(UInventoryFragment_Eqquippable::StaticClass()));
 	if (!EquippableFragment) return;
 
 	const TArray<TObjectPtr<UItemActions>> TargetActions  =  bIsEquip ? EquippableFragment->Actions : EquippableFragment->UnActions;
 	
 		for (const TObjectPtr<UItemActions>& Action : TargetActions)
 		{
 			if (Action)
 			{
 				Action->Execute(character, ItemInstance);
 			}
 		}
 	
	

}
  
void UEquipmentInstance::InitializeEquipment(UItemInstance* ItemInstance, ACharacter* character)
{
if (!ItemInstance) return;
	
	SourceItemInstance = ItemInstance;
	
	const UInventoryFragment_Eqquippable* EquippableFragment= 
		Cast<UInventoryFragment_Eqquippable>(ItemInstance->FindFragmentByClass(UInventoryFragment_Eqquippable::StaticClass()));

	if (!EquippableFragment) return;
	
	EquipmentDefinition =  EquippableFragment->EquipmentDefinition;
	HandleEquipment(character);

}

void UEquipmentInstance::HandleEquipment(ACharacter* character)
{
	UEquipmentDefinition* DefinitionCDO = EquipmentDefinition.GetDefaultObject();
	if (!DefinitionCDO) return;
	 SpawnedEquipmentActor= GetWorld()->SpawnActor(DefinitionCDO->EquipmentActorClass);
	if (!SpawnedEquipmentActor) return;
	
	SpawnedEquipmentActor->AttachToComponent
	(character->GetMesh(), 
		FAttachmentTransformRules::SnapToTargetIncludingScale, 
		DefinitionCDO->AttachSocketName);
	float MovementSpeedIncrease= SourceItemInstance->GetStatsValue(FGameplayTag::RequestGameplayTag(FName("Item.Stat.MovementSpeed")));
	character->GetCharacterMovement()->MaxWalkSpeed+= MovementSpeedIncrease;
 	ReadActions(SourceItemInstance, character,true);
}

void UEquipmentInstance::HandleUNEquipment(ACharacter* character)
{
	float MovementSpeedIncrease= SourceItemInstance->GetStatsValue(FGameplayTag::RequestGameplayTag(FName("Item.Stat.MovementSpeed")));
	character->GetCharacterMovement()->MaxWalkSpeed-= MovementSpeedIncrease;

	if (SpawnedEquipmentActor)
	{
		SpawnedEquipmentActor->Destroy();
		SpawnedEquipmentActor = nullptr;
	}
 	ReadActions(SourceItemInstance, character,false);
	
}


