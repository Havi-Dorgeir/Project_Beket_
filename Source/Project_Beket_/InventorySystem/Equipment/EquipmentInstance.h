// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UObject/Object.h"
#include "EquipmentInstance.generated.h"

class UItemInstance;
class UEquipmentDefinition;
/**
 * 
 */
UCLASS(BlueprintType)
class PROJECT_BEKET__API UEquipmentInstance : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<UEquipmentDefinition> EquipmentDefinition;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UItemInstance> SourceItemInstance;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> SpawnedEquipmentActor;

	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACharacter> OwnerCharacter;
	
	UFUNCTION(BlueprintCallable)
	void InitializeEquipment(UItemInstance* itemInstance, ACharacter* character);

	
	UFUNCTION(BlueprintCallable)
	void HandleEquipment(ACharacter* character);
	
	UFUNCTION(BlueprintCallable)
	void HandleUNEquipment(ACharacter* character);
};
