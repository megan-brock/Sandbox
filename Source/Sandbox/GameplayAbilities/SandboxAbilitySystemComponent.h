#pragma once
#include "AbilitySystemComponent.h"
#include "SandboxAbilitySystemComponent.generated.h"

class UAbilityPromptInfoDataAsset;
struct FAbilityPromptInfo;
struct FGameplayEventData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnAbilityGranted, 
	FAbilityPromptInfo, PromptInfo, 
	FGameplayAbilitySpecHandle, AbilitySpecHandle);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnAbilityRevoked, 
	FGameplayAbilitySpecHandle, AbilitySpecHandle);

DECLARE_DYNAMIC_DELEGATE_TwoParams(
	FOnQueuedAbilityStarted,
	FGameplayAbilitySpecHandle, AbilitySpecHandle,
	FGameplayEventData, EventData);

DECLARE_DYNAMIC_DELEGATE_TwoParams(
	FOnQueuedAbilityFinished,
	FGameplayAbilitySpecHandle, AbilitySpecHandle,
	FGameplayEventData, EventData);

DECLARE_DYNAMIC_DELEGATE_TwoParams(
	FOnQueuedAbilityCancelled,
	FGameplayAbilitySpecHandle, AbilitySpecHandle,
	FGameplayEventData, EventData);

USTRUCT(BlueprintType)
struct FQueuedAbility
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abilities")
	FGameplayEventData AbilityEventData;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abilities")
	float BasePriority = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abilities")
	float AgingRate = 0.1f;
	
	UPROPERTY(BlueprintReadOnly, Category="Abilities")
	float TimeAdded = 0.0f;
	
	FOnQueuedAbilityStarted OnStarted;
	FOnQueuedAbilityFinished OnFinished;
	FOnQueuedAbilityCancelled OnCancelled;

	float GetEffectivePriority(float CurrentTime) const
	{
		return BasePriority * ((CurrentTime - TimeAdded) * AgingRate);
	}
};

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
	FGameplayTag QueueExecutingTag;
	
public:
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void BroadcastExistingAbilities();

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	bool CanActivateAbility(FGameplayAbilitySpecHandle SpecHandle) const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Abilities")
	bool IsAbilityActive(FGameplayAbilitySpecHandle SpecHandle) const;
	
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void QueueAbility(
		FQueuedAbility Ability, 
		FOnQueuedAbilityStarted OnStarted, 
		FOnQueuedAbilityFinished OnFinished, 
		FOnQueuedAbilityCancelled OnCancelled);
	
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	FGameplayAbilitySpecHandle GrantAbilityWithTarget(
		TSubclassOf<UGameplayAbility> AbilityClass,
		UObject* Target,
		int32 AbilityLevel = 1,
		int32 InputID = -1);
	
protected:
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnRemoveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	
	virtual void NotifyAbilityActivated(const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability) override;
	virtual void NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, bool bWasCancelled) override;
	
private:
	UPROPERTY()
	TArray<FQueuedAbility> AbilityQueue;

	FGameplayAbilitySpecHandle ActiveAbilityHandle;
	
	bool IsWaitingForActivation = false;
	bool IsExecutingQueue = false;
	
private:
	void SortQueue();
	void TryExecuteNextAbility();
	void SetIsExecuting(bool IsExecuting);
};
