#include "SandboxAbilitySystemComponent.h"
#include "AbilityPromptInfo.h"
#include "SandboxAbility.h"

void USandboxAbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	
	if (AbilityPromptInfoDataAsset && AbilitySpec.Ability)
	{
		FGameplayTag AbilityTag = AbilitySpec.Ability->GetAssetTags().First();
		FAbilityPromptInfo PromptInfo = AbilityPromptInfoDataAsset->GetAbilityPromptInfoByTag(AbilityTag);
		
		if (USandboxAbility* SandboxAbility = Cast<USandboxAbility>(AbilitySpec.Ability))
		{
			PromptInfo = SandboxAbility->CustomizeAbilityPromptInfo(PromptInfo, AbilitySpec, AbilitySpec.SourceObject.Get());
		}
		
		OnAbilityGranted.Broadcast(PromptInfo, AbilitySpec.Handle);
	}
}

void USandboxAbilitySystemComponent::OnRemoveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	OnAbilityRevoked.Broadcast(AbilitySpec.Handle);

	if (AbilitySpec.Handle == ActiveAbilityHandle && AbilityQueue.Num() > 0)
	{
		AbilityQueue[0].OnCancelled.ExecuteIfBound(ActiveAbilityHandle, AbilityQueue[0].AbilityEventData);
	}
	
	Super::OnRemoveAbility(AbilitySpec);
}

void USandboxAbilitySystemComponent::NotifyAbilityActivated(const FGameplayAbilitySpecHandle Handle,
	UGameplayAbility* Ability)
{
	Super::NotifyAbilityActivated(Handle, Ability);
	
	if (IsWaitingForActivation)
	{
		ActiveAbilityHandle = Handle;
		IsWaitingForActivation = false;
	}
}

void USandboxAbilitySystemComponent::NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability,
                                                        bool bWasCancelled)
{
	Super::NotifyAbilityEnded(Handle, Ability, bWasCancelled);
	
	if (Handle != ActiveAbilityHandle)
	{
		return;
	}

	if (!AbilityQueue.IsValidIndex(0))
	{
		ActiveAbilityHandle = FGameplayAbilitySpecHandle();
		SetIsExecuting(false);
		return;
	}
	
	FQueuedAbility QueuedAbility = AbilityQueue[0];
	AbilityQueue.RemoveAt(0);
	ActiveAbilityHandle = FGameplayAbilitySpecHandle();
	
	if (bWasCancelled)
	{
		QueuedAbility.OnCancelled.ExecuteIfBound(ActiveAbilityHandle, QueuedAbility.AbilityEventData);
	}
	else
	{
		QueuedAbility.OnFinished.ExecuteIfBound(ActiveAbilityHandle, QueuedAbility.AbilityEventData);
	}

	SetIsExecuting(false);
	TryExecuteNextAbility();
}

void USandboxAbilitySystemComponent::BroadcastExistingAbilities()
{
	// Lock the scope to safely iterate over activatable abilities
	FScopedAbilityListLock ActiveScopeLock(*this);
	
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilityPromptInfoDataAsset && AbilitySpec.Ability)
		{
			FGameplayTag AbilityTag = AbilitySpec.Ability->GetAssetTags().First();
			FAbilityPromptInfo PromptInfo = AbilityPromptInfoDataAsset->GetAbilityPromptInfoByTag(AbilityTag);
			
			if (USandboxAbility* SandboxAbility = Cast<USandboxAbility>(AbilitySpec.Ability))
			{
				PromptInfo = SandboxAbility->CustomizeAbilityPromptInfo(PromptInfo, AbilitySpec, AbilitySpec.SourceObject.Get());
			}
			
			OnAbilityGranted.Broadcast(PromptInfo, AbilitySpec.Handle);
		}
	}
}

bool USandboxAbilitySystemComponent::CanActivateAbility(FGameplayAbilitySpecHandle SpecHandle) const
{
	FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(SpecHandle);
	if (!Spec || !Spec->Ability)
	{
		return false;
	}
	
	return Spec->Ability->CanActivateAbility(SpecHandle, AbilityActorInfo.Get(), nullptr, nullptr, nullptr);
}

bool USandboxAbilitySystemComponent::IsAbilityActive(FGameplayAbilitySpecHandle SpecHandle) const
{
	const FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(SpecHandle);
	return Spec ? Spec->IsActive() : false;
}

void USandboxAbilitySystemComponent::QueueAbility(
	FQueuedAbility Ability, 
	FOnQueuedAbilityStarted OnStarted,
	FOnQueuedAbilityFinished OnFinished, 
	FOnQueuedAbilityCancelled OnCancelled)
{
	if (!Ability.AbilityEventData.EventTag.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Queued ability has no event tag"));
		return;
	}
	
	Ability.OnStarted = OnStarted;
	Ability.OnFinished = OnFinished;
	Ability.OnCancelled = OnCancelled;
	
	Ability.TimeAdded = GetWorld()->GetTimeSeconds();
	AbilityQueue.Add(Ability);
	
	if (!IsExecutingQueue)
	{
		TryExecuteNextAbility();
	}
}

FGameplayAbilitySpecHandle USandboxAbilitySystemComponent::GrantAbilityWithTarget(
	TSubclassOf<UGameplayAbility> AbilityClass, UObject* Target, int32 AbilityLevel, int32 InputID)
{
	FGameplayAbilitySpec AbilitySpec(
		AbilityClass,
		AbilityLevel,
		InputID,
		Target);

	return GiveAbility(AbilitySpec);
}

void USandboxAbilitySystemComponent::SortQueue()
{
	const float Now = GetWorld()->GetTimeSeconds();
	AbilityQueue.Sort([Now](const FQueuedAbility& A, const FQueuedAbility& B)
	{
		return A.GetEffectivePriority(Now) > B.GetEffectivePriority(Now);
	});
}

void USandboxAbilitySystemComponent::TryExecuteNextAbility()
{
	if (IsExecutingQueue)
	{
		return;
	}
	
 	if (!AbilityQueue.IsValidIndex(0))
	{
		SetIsExecuting(false);
		return;
	}

	SetIsExecuting(true);
	SortQueue();
	IsWaitingForActivation = true;
	
	const FQueuedAbility Ability = AbilityQueue[0];
	const FGameplayTag EventTag = Ability.AbilityEventData.EventTag;
	
	int32 TriggeredCount = HandleGameplayEvent(EventTag, &Ability.AbilityEventData);
	if (TriggeredCount == 0)
	{
		AbilityQueue.RemoveAt(0);
		
		Ability.OnCancelled.ExecuteIfBound(ActiveAbilityHandle, Ability.AbilityEventData);
		
		SetIsExecuting(false);
		TryExecuteNextAbility();
	}
	else
	{
		Ability.OnStarted.ExecuteIfBound(ActiveAbilityHandle, Ability.AbilityEventData);
	}
}

void USandboxAbilitySystemComponent::SetIsExecuting(bool IsExecuting)
{
	IsExecutingQueue = IsExecuting;
	
	if (!QueueExecutingTag.IsValid())
	{
		return;
	}
	
	const bool hasTag = HasMatchingGameplayTag(QueueExecutingTag);
	if (IsExecutingQueue && !hasTag)
	{
		AddLooseGameplayTag(QueueExecutingTag);
	}
	else if (!IsExecutingQueue && hasTag)
	{
		RemoveLooseGameplayTag(QueueExecutingTag);
	}
}
