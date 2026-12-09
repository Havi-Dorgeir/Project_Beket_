
#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Object.h"
#include "ItemDefinition.generated.h"
class UInventoryItemFragment;

UENUM(BlueprintType)
enum class E_itemRarity: uint8 
{
	None,
	Common,
	Uncommon,
	Rare,
	Epic,
	Legendary,
	Mythical
	
	
};
/** 
 * 
 */
UCLASS(Blueprintable, BlueprintType, Abstract, Const)
class PROJECT_BEKET__API UItemDefinition : public UObject
{
	GENERATED_BODY()
public:	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	E_itemRarity ItemRarity = E_itemRarity::None;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	FText ItemName;
	 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	FGameplayTagContainer TagContainer;
	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	FText ItemDescription;
 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	TObjectPtr<UTexture2D> ItemIcon;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	bool CanBeDestroyed=true;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced ,Category = "Fragment Array")
	TArray<TObjectPtr<UInventoryItemFragment>> ItemFragments;
	
	UFUNCTION(BlueprintCallable,BlueprintPure, meta=(DeterminesOutputType = "FragmentClass"))
	static const UInventoryItemFragment* FindFragmentByClass( const TSubclassOf<UItemDefinition> ItemDefinition, const TSubclassOf<UInventoryItemFragment> FragmentClass);
};
