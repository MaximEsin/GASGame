// Aragain

#pragma once

#include "CoreMinimal.h"
#include "Characters/GAS_BaseCharacter.h"
#include "GAS_EnemyCharacter.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;

UCLASS()
class GASGAME_API AGAS_EnemyCharacter : public AGAS_BaseCharacter
{
	GENERATED_BODY()

public:
	AGAS_EnemyCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI")
	float AcceptanceRadius{ 500.0f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI")
	float MinAttackDelay{ 0.1f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI")
	float MaxAttackDelay{ 0.5f };

	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();

protected:
	virtual void BeginPlay() override;
	virtual void HandleDeath() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
