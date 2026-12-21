#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Sandbox/Character/BodyControl.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(BlueprintType)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class IInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	void Interact(AActor* Interactor, UBodyControl* InteractingHand);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	void InteractAlt(AActor* Interactor, UBodyControl* InteractingHand);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	FText GetPromptText() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	FText GetAltPromptText() const;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	bool IsInteractable() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	AActor* GetRequiredHeldItemInstance() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	FGameplayTag GetInteractAbilityTriggerTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	FGameplayTag GetInteractAlternateAbilityTriggerTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	FGameplayTag GetRequiredHeldItemTag() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interactable")
	UAnimMontage* GetInteractMontage(bool UseLeftHand) const;
};