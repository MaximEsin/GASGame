// Aragain


#include "UI/GAS_WidgetComponent.h"
#include "Characters/GAS_BaseCharacter.h"
#include "AbilitySystem/GAS_AbilitySystemComponent.h"
#include "AbilitySystem/GAS_AttributeSet.h"

void UGAS_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();

	InitAbilitySystemData();
	if (!GASCharacter.IsValid()) return;

	if (!IsASCInitialized())
	{
		GASCharacter->OnASCInitialized.AddDynamic(this, &ThisClass::OnASCInitialized);
	}
}

void UGAS_WidgetComponent::InitAbilitySystemData()
{
	GASCharacter = Cast<AGAS_BaseCharacter>(GetOwner());
	if (!GASCharacter.IsValid()) return;

	AttributeSet = Cast<UGAS_AttributeSet>(GASCharacter->GetAttributeSet());
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(GASCharacter->GetAbilitySystemComponent());
}

bool UGAS_WidgetComponent::IsASCInitialized() const
{
	return AbilitySystemComponent.IsValid() && AttributeSet.IsValid();
}

void UGAS_WidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(ASC);
	AttributeSet = Cast<UGAS_AttributeSet>(AS);
}
