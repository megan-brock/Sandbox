#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Placeable.generated.h"

UINTERFACE(BlueprintType)
class UPlaceable : public UInterface
{
	GENERATED_BODY()
};

class IPlaceable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Placeable")
	void Place(AActor* PlacingActor, UBodyControl* PlacingHand, FTransform Transform);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Placeable")
	void SetPlacementTransform(FTransform Transform);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Placeable")
	FTransform GetPlacementTransform() const;
};
