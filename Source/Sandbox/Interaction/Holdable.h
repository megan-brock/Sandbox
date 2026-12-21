#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Holdable.generated.h"

UINTERFACE(BlueprintType)
class UHoldable : public UInterface
{
	GENERATED_BODY()
};

class IHoldable
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	void Hold(AActor* Holder, FGameplayTag HoldingHandTag);	
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	void Drop(AActor* Holder, FGameplayTag HoldingHandTag);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	bool IsHeld() const;	
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	FGameplayTag GetHoldableItemTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	FGameplayTag GetPreferredHandTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	FGameplayTag GetHoldAbilityTriggerTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	UAnimSequence* GetHoldSequence(bool UseLeftHand) const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Holdable")
	bool ShouldEnableCollisionWhileHeld() const;
};
