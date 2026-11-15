// Aragain

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "GAS_WidgetComponent.generated.h"

class AGAS_BaseCharacter;
class UGAS_AbilitySystemComponent;
class UGAS_AttributeSet;

UCLASS()
class GASGAME_API UGAS_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	TWeakObjectPtr<AGAS_BaseCharacter> GASCharacter;
	TWeakObjectPtr<UGAS_AbilitySystemComponent> AbilitySystemComponent;
	TWeakObjectPtr<UGAS_AttributeSet> AttributeSet;

	void InitAbilitySystemData();
	bool IsASCInitialized() const;

	UFUNCTION()
	void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);
};
