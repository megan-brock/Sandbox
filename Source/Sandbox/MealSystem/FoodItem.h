#pragma once

#include "CoreMinimal.h"
#include "FoodType.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Sandbox/Interaction/Holdable.h"
#include "Sandbox/Interaction/Interactable.h"
#include "Sandbox/Interaction/Placeable.h"
#include "FoodItem.generated.h"

class UCustomerMealComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBite, UCustomerMealComponent*, Customer);

UCLASS(Blueprintable)
class AFoodItem : public AActor, public IInteractable, public IHoldable, public IPlaceable
{
public:
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	EFoodType FoodType;

public:
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable, Category = FoodItem)
	bool HasRemaining();
	
	UFUNCTION(BlueprintCallable, Category = FoodItem)
	bool RemovePortion();
	
	UFUNCTION(BlueprintCallable, Category = FoodItem)
	virtual void TakeBite(UCustomerMealComponent* Customer);

	UFUNCTION(BlueprintCallable, Category = FoodItem)
	bool TryCollect();
	
	UPROPERTY( BlueprintAssignable, Category = FoodItem)
	FOnFinished OnFinished;
	
	UPROPERTY( BlueprintAssignable, Category = FoodItem)
	FOnBite OnBite;

	UPROPERTY(BlueprintReadOnly, Category = FoodItem)
	FTransform PlacementTransform;
	
	UPROPERTY(BlueprintReadWrite, Category = FoodItem)
	FTransform OriginalInteractTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	FGameplayTag InteractAbilityTriggerTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	FGameplayTag HoldAbilityTriggerTag;

public: // IInteractable
	virtual bool IsInteractable_Implementation() const override { return Interactable; };
	virtual bool ShouldReachTowards_Implementation() const override { return true; };
	virtual FGameplayTag GetRequiredHeldItemTag_Implementation() const override;
	virtual FGameplayTag GetInteractAbilityTriggerTag_Implementation() const override { return InteractAbilityTriggerTag; };
	
public: // IHoldable
	virtual void Hold_Implementation(AActor* Holder, FGameplayTag HoldingHandTag) override { IsHeld = true; };
	virtual void Drop_Implementation(AActor* Holder, FGameplayTag HoldingHandTag) override { IsHeld = false; };
	virtual bool IsHeld_Implementation() const override { return IsHeld; };
	virtual bool ShouldEnableCollisionWhileHeld_Implementation() const override { return false; };
	virtual FGameplayTag GetHoldAbilityTriggerTag_Implementation() const override { return HoldAbilityTriggerTag; };
	virtual FGameplayTag GetHoldableItemTag_Implementation() const override { return FGameplayTag::RequestGameplayTag(FName("State.Holding.Food")); };
	
public: // IPlaceable
	virtual void Place_Implementation(AActor* PlacingActor, UBodyControl* PlacingHand, FTransform Transform) override;
	virtual void SetPlacementTransform_Implementation(FTransform Transform) override;
	virtual FTransform GetPlacementTransform_Implementation() const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = FoodItem)
	int BitesToFinish = 1;
	
	UPROPERTY(BlueprintReadOnly, Category = FoodItem)
	int BitesRemaining = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	bool NeedsCollectionAfterFinishing;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	bool ReadyForCollection;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = FoodItem)
	bool Interactable = true;

private:
	bool IsHeld = false;
};
