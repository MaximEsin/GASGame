// Aragain

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GAS_GameplayAbility.h"
#include "Navigation/PathFollowingComponent.h"
#include "GAS_SearchForTarget.generated.h"

class AGAS_EnemyCharacter;
class AAIController;
class UGAS_WaitGameplayEvent;
class UAbilityTask_WaitDelay;
class AGAS_BaseCharacter;
class UAITask_MoveTo;

UCLASS()
class GASGAME_API UGAS_SearchForTarget : public UGAS_GameplayAbility
{
	GENERATED_BODY()

public:
	UGAS_SearchForTarget();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	TWeakObjectPtr<AGAS_EnemyCharacter> OwningEnemy;
	TWeakObjectPtr<AAIController> OwningAIController;
	TWeakObjectPtr<AGAS_BaseCharacter> TargetBaseCharacter;

private:

	UPROPERTY()
	TObjectPtr<UGAS_WaitGameplayEvent> WaitGameplayEventTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> SearchDelayTask;

	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> MoveToLocationOrActorTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> AttackDelayTask;

	void StartSearch();

	UFUNCTION()
	void EndAttackEventReceived(FGameplayEventData Payload);

	UFUNCTION()
	void Search();

	UFUNCTION()
	void MoveToTargetAndAttack();

	UFUNCTION()
	void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);

	UFUNCTION()
	void Attack();
};
