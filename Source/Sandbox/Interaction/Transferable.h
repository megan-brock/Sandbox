#pragma once

#include "CoreMinimal.h"
#include "Transferable.generated.h"

UINTERFACE(BlueprintType)
class UTransferable : public UInterface
{
	GENERATED_BODY()
};

class ITransferable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Transferable")
	bool ShouldDestroyOnTransfer();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Transferable")
	UAnimMontage* GetTransferMontage(bool UseLeftHand) const;
};
