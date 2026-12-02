#include "FoodItem.h"
#include "CustomerMealComponent.h"
#include "MealParticipant.h"

void AFoodItem::BeginPlay()
{
	Super::BeginPlay();
	
	PlacementTransform = GetActorTransform();
	BitesRemaining = BitesToFinish;
}

bool AFoodItem::HasRemaining()
{
	return BitesRemaining > 0;
}

bool AFoodItem::RemovePortion()
{
	if (BitesRemaining <= 0)
	{
		return false;
	}
	
	BitesRemaining--;
	
	if (BitesRemaining <= 0)
	{
		if (NeedsCollectionAfterFinishing)
		{
			ReadyForCollection = true;
			Interactable = false;
		}
		else
		{
			SetActorHiddenInGame(true);
			DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			SetActorEnableCollision(false);
			
			OnFinished.Broadcast();
		}
	}
	
	return true;
}

void AFoodItem::TakeBite(UCustomerMealComponent* Customer)
{
	RemovePortion();
	OnBite.Broadcast(Customer);
}

bool AFoodItem::TryCollect()
{
	if (!NeedsCollectionAfterFinishing || !ReadyForCollection)
	{
		return false;
	}
	
	ReadyForCollection = false;
	
	OnFinished.Broadcast();
	
	return true;
}

FGameplayTag AFoodItem::GetRequiredHeldItemTag_Implementation() const
{
	switch (FoodType)
	{
		case EFoodType::Drink:
		case EFoodType::Hand:
			return FGameplayTag::EmptyTag;
		case EFoodType::Spoon:
			return FGameplayTag::RequestGameplayTag(FName("State.Holding.Spoon"));
		case EFoodType::Fork:
			return FGameplayTag::RequestGameplayTag(FName("State.Holding.Fork"));		
	}
	return IInteractable::GetRequiredHeldItemTag_Implementation();
}

void AFoodItem::Place_Implementation(AActor* PlacingActor, UBodyControl* PlacingHand, FTransform Transform)
{
	PlacementTransform = Transform;
	SetActorTransform(Transform);
}

void AFoodItem::SetPlacementTransform_Implementation(FTransform Transform)
{
	PlacementTransform = Transform;
}

FTransform AFoodItem::GetPlacementTransform_Implementation() const
{
	return PlacementTransform;
}
