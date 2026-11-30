#pragma once
#include "AbilitySystemComponent.h"
#include "SandboxAbilitySystemComponent.generated.h"

class UAbilityPromptInfoDataAsset;
struct FAbilityPromptInfo;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnAbilityGranted, 
	FAbilityPromptInfo, PromptInfo, 
	FGameplayAbilitySpecHandle, AbilitySpecHandle);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnAbilityRevoked, 
	FGameplayAbilitySpecHandle, AbilitySpecHandle);

UCLASS()
class USandboxAbilitySystemComponent : public UAbilitySystemComponent
{
public:
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, Category = "Abilities")
	FOnAbilityGranted OnAbilityGranted;

	UPROPERTY(BlueprintAssignable, Category = "Abilities")
	FOnAbilityRevoked OnAbilityRevoked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
	TObjectPtr<UAbilityPromptInfoDataAsset> AbilityPromptInfoDataAsset;

public:
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void BroadcastExistingAbilities();

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	bool CanActivateAbility(FGameplayAbilitySpecHandle SpecHandle) const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Abilities")
	bool IsAbilityActive(FGameplayAbilitySpecHandle SpecHandle) const;
	
protected:
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	TQueue<FGameplayAbilitySpecHandle> QueuedAbilities;
	
protected:
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnRemoveAbility(FGameplayAbilitySpec& AbilitySpec) override;
};
